// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/SJZGameManager.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Algo/RandomShuffle.h"
#include "SJZ/Framework/CardActor.h"
#include "SJZ/Framework/DialoageManager.h"
#include "SJZ/Framework/EnemyCard.h"

void USJZGameManager::InitialManagerInCurrWorldInternel(FCardsManagerInitData& Data)
{
	
	mWorld = GetWorld();
	check(mWorld);
	mTimerManager = &GetWorld()->GetTimerManager();
	check(mTimerManager);
	mSpawnData = Data;
	InitialCardGroup();
	InitialEnemyGroup();
	InitialTurn();
}

bool USJZGameManager::CreateCardData(FCardSaveData& Data)
{
	//如果是网络模式，这里需要被GM调用不能随便调用，随机不可控
	if (!CurrCards.IsEmpty())
	{
		FCardSaveData Car =  CurrCards.Pop();
		UpdateCardsNumDelegate();
		Data  = Car;
		
		return true;
	}
	return false;
}

void USJZGameManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	InitialJocker();//小丑牌是外部调用并注册，时机不确定，初始化一定要放在靠前面调用的位置；
}

void USJZGameManager::InitialCardGroup()
{
	for (int32 j=1;j<=4;j++)
	{
		for (int32 i = 1;i<=10;i++)
		{
			CurrCards.Push(FCardSaveData((ECardType)j,false,i,i,false));
		}
	}
	//如果是网络模式，这里需要在GM中提交生成申请，随机不可控
	int32 It = FMath::RandRange(0,39);
	int32 Tar = FMath::RandRange(0,39);
	for(int32 i = 0;i<40;i++)
	{
		Swap(CurrCards[It],CurrCards[Tar]);
		It = Tar;
		Tar = FMath::RandRange(0,39);
	}
}

void USJZGameManager::InitialEnemyGroup()
{
	check(mSpawnData.EnemyDatatable)
	TArray<FEnemyTableST*>Rows;
	
	mSpawnData.EnemyDatatable->GetAllRows("",Rows);
	if (ensure(!Rows.IsEmpty()))
	{
		TArray<ECardType> StageBossTypes
		{
			ECardType::Spades,
			ECardType::Hearts,
			ECardType::Clubs,
			ECardType::Diamonds
		};
		BossCard.Empty();
		for (auto& i:Rows)
		{
			Algo::RandomShuffle(StageBossTypes);
			BossCard.Append(StageBossTypes);
		};
	}
}

void USJZGameManager::GetUsedCard_Internel(int32 Count)
{
	AddUsedCount = Count;
	if (GetUsedCardTimer.IsValid())
	{
		mWorld->GetTimerManager().UnPauseTimer(GetUsedCardTimer);
	}
	else
	{
		mWorld->GetTimerManager().SetTimer(
	GetUsedCardTimer,
	this,
	&USJZGameManager::AddUsedCardTimer,
	0.1,
	true);
	}
}

void USJZGameManager::AddCardbyBuff_Internel(int32 Count)
{
	AddCount = Count;

	if (GetCardTimer.IsValid())
	{
		mWorld->GetTimerManager().UnPauseTimer(GetCardTimer);
	}
	else
	{
		mWorld->GetTimerManager().SetTimer(
	GetCardTimer,
	this,
		&USJZGameManager::AddCardTimer,
	0.1,
	true);
	}
}

void USJZGameManager::ReduceEnemyAttack_Internel(int32 ReduceAttack)
{
	EnemyData.CardData.Attack = FMath::Max(1,EnemyData.CardData.Attack-ReduceAttack);
	OnReducceAttack.Broadcast(EnemyData.CardData.Attack);
}


void USJZGameManager::AddUsedCardInternel(FCardSaveData& Data)
{
	UsedCards.Push(Data);
	OnUpdateUsedCard.Broadcast(UsedCards.Num());
}

void USJZGameManager::GetOneUsedCard()
{
	if (!UsedCards.IsEmpty())
	{
		int32 Index =  FMath::RandRange(0,UsedCards.Num()-1);
		AddCard(UsedCards[Index]);
		if (UsedCards.Num()!=1)
		{
			UsedCards.RemoveAtSwap(Index);
		}
		else
		{
			UsedCards.Empty();
		}
		OnUpdateUsedCard.Broadcast(UsedCards.Num());
	}
}

void USJZGameManager::PressedCardInternel(int32 Hash)
{
	CurrFollowCard.Hash = Hash;
	CurrFollowCard.Index = CardMap[Hash];
	CurrFollowCard.CurrFollowCard = Cards[CurrFollowCard.Index];

	CurrFollowCard.CurrFollowCard->SetPressedState(true);
	StartFollowMouse();
}

void USJZGameManager::ReleasedCardInternel(int32 Hash)
{
	EndFollowMouse();
	CurrFollowCard.CurrFollowCard->SetPressedState(false);
	UpdateAllCardsTransform();
}


void USJZGameManager::StartFollowMouse()
{
	if (FollowHandle.IsValid())
	{
		mWorld->GetTimerManager().PauseTimer(FollowHandle);
	}
	if (FollowHandle.IsValid())
	{
		mWorld->GetTimerManager().UnPauseTimer(FollowHandle);
		return;
	}
	mWorld->GetTimerManager().SetTimer(
		FollowHandle,
		this,
		&USJZGameManager::UpdateTransformOnPressed,
		0.02,
		true
	);
}

void USJZGameManager::EndFollowMouse()
{
	mWorld->GetTimerManager().PauseTimer(FollowHandle);
}

void USJZGameManager::UpdateTransformOnPressed()
{
	APlayerController* PC =  mWorld->GetGameInstance()->GetLocalPlayers()[0]->PlayerController;
	FVector2D ScreenPosition = UWidgetLayoutLibrary::GetViewportScale(mWorld)*UWidgetLayoutLibrary::GetMousePositionOnViewport(mWorld);
	FVector MouseWorldPos;
	FVector Dir;
	UGameplayStatics::DeprojectScreenToWorld(PC,ScreenPosition,MouseWorldPos,Dir);
	FVector NewPos = FVector(
		(Dir.X*(-MouseWorldPos.Z)/Dir.Z)+MouseWorldPos.X,
		(Dir.Y*(-MouseWorldPos.Z)/Dir.Z)+MouseWorldPos.Y,
		30.+mSpawnData.CenterPos.Z
		);
	CurrFollowCard.CurrFollowCard->SetPos(NewPos);
	CheckNeedSwap(NewPos);
}

void USJZGameManager::CheckNeedSwap(FVector& NewPos)
{
	if (CurrFollowCard.isInVaild()){return;}
	int32 CardsNum = Cards.Num();
	if (CardsNum > 1)
	{
		bool NeedSwap = false;
		if (CurrFollowCard.Index+1 < CardsNum)
		{
			NeedSwap = NewPos.Y>Cards[CurrFollowCard.Index+1]->GetCardPos().Y;
			if (NeedSwap)
			{
				Cards.Swap(CurrFollowCard.Index,CurrFollowCard.Index+1);
				Swap(CardMap[GetTypeHash(Cards[CurrFollowCard.Index])],CardMap[GetTypeHash(Cards[CurrFollowCard.Index+1])]);
				CurrFollowCard.Index++;
			}
		}
		if (!NeedSwap && CurrFollowCard.Index-1 > -1 )
		{
			NeedSwap = NewPos.Y < Cards[CurrFollowCard.Index-1]->GetCardPos().Y;
			if (NeedSwap)
			{
				Cards.Swap(CurrFollowCard.Index,CurrFollowCard.Index-1);
				Swap(CardMap[GetTypeHash(Cards[CurrFollowCard.Index])],CardMap[GetTypeHash(Cards[CurrFollowCard.Index-1])]);
				CurrFollowCard.Index--;
			}
		}
		if (NeedSwap){UpdateAllCardsTransform();}
		UE_LOG(LogTemp,Log,TEXT("NeedUpdate = %d"),NeedSwap);
	}
	
}

int32 USJZGameManager::AddCard(FCardSaveData& Data)
{
	if (!CurrCards.IsEmpty())
	{
		UGameplayStatics::PlaySound2D(mWorld,mSpawnData.GetCardSound);
		return AddCardInternel(mSpawnData.CardClass,Data);;
	}
	return 0;
}


void USJZGameManager::UpdateAllCardsTransform()
{
	if (Cards.Num()>0)
	{
		bool isEven = (Cards.Num() % 2) == 0;
		int32 halfCount = Cards.Num() / 2;
		bool haveFull = ((Cards.Num()-1)*mSpawnData.CardDis > mSpawnData.CardBorder);
		float FullDis = mSpawnData.CardBorder/(FMath::Max(0.01,(float)(Cards.Num()-1)));
		for (int i = 0;i<Cards.Num();i++)
		{
			Cards[i]->UpdateTransform(GetCardTransformByIndex(i,isEven,halfCount,haveFull,FullDis));
		}
	}
}

FTransform USJZGameManager::GetCardTransformByIndex(int32 Index,bool isEven, int32 HalfCount, bool HaveFull, float FullDis)
{
	FVector NewLocation;
	NewLocation.Z = Index*2;
	if (!isEven&&HalfCount==Index)
	{
		NewLocation.X = mSpawnData.CenterPos.X+(float(HalfCount)+0.35)*mSpawnData.HighStep;
		NewLocation.Y = mSpawnData.CenterPos.Y;
		NewLocation.Z += mSpawnData.CenterPos.Z;
		return FTransform(NewLocation);
	}
	//else
	bool isLeft = Index<HalfCount;
	float Dis = HaveFull?FullDis:mSpawnData.CardDis;
	if (isLeft)
	{
	 	Index = (HalfCount-1-Index)%HalfCount;
	}
	else
	{
		Index = (isEven?Index:Index-1)%HalfCount;
	}
	NewLocation.X = mSpawnData.CenterPos.X+(HalfCount-Index)*mSpawnData.HighStep;
	NewLocation.Y = Dis*(Index+(isEven?0.5:1));
	NewLocation.Y = mSpawnData.CenterPos.Y+(isLeft?-1:1)*NewLocation.Y;
	NewLocation.Z += mSpawnData.CenterPos.Z;
	
	//UE_LOG(LogTemp,Error,TEXT("------------------------------------------"))
	//UE_LOG(LogTemp,Error,TEXT(" Even = %f"),isEven?0.5:1)
	//UE_LOG(LogTemp,Error,TEXT(" index = %d"),Index)
	//UE_LOG(LogTemp,Error,TEXT(" Last = %f"),(Index+isEven?0.5:1))
	//UE_LOG(LogTemp,Error,TEXT("------------------------------------------"))
	//UE_LOG(LogTemp,Error,TEXT(" Pos = %s"),*NewLocation.ToString())
	FRotator NewRotation;
	NewRotation.Yaw = (isLeft?-1:1)*mSpawnData.AngleStep*(isEven?Index:Index+1);
	FTransform NewTransform =  FTransform(NewLocation);
	NewTransform.SetRotation(NewRotation.Quaternion());
	return NewTransform;
}

int32 USJZGameManager::AddCardInternel(const TSubclassOf<AActor>& CardClass,FCardSaveData& Data)
{
	check(mWorld);
	AActor* Card =  mWorld->SpawnActor(CardClass,&mSpawnData.SpawnPos,&mSpawnData.SpawnRotator);
	check(Card);
	ICardInterface* CardInterface = Cast<ICardInterface>(Card);
	if (ensure(CardInterface))
	{
		int32 Hash = GetTypeHash(CardInterface);
		CardInterface->UsedCardInit(Hash,Data);
		CardMap.Emplace( Hash,Cards.Emplace(CardInterface));
		
		UpdateAllCardsTransform();
		return Hash;
	}
	return -1;
}

void USJZGameManager::RemoveCardInternel(const int32& Hash,bool isDestory ,const FVector& Pos)
{
	auto It = CardMap.Find(Hash);
	if (ensure(It))
	{
		int32 Index  = CardMap[Hash];
		Cards[Index]->NeedRemove(isDestory,Pos);
		CardMap.Remove(Hash);
		if (Cards.Num()==0){Cards.Empty();return;}
		if (Index==Cards.Num()-1)
		{
			Cards.Pop();
		}
		else
		{
			Cards.RemoveAt(Index);
			for (int32 i = Index;i<Cards.Num();i++)
			{
				CardMap[GetTypeHash(Cards[i])] = i;
			};
			//swap
			//CardMap[GetTypeHash(Cards.Last())] = Index;
			//Cards.RemoveAtSwap(Index);
		}
		UpdateAllCardsTransform();
	}
}

void USJZGameManager::UpdateCardsNumDelegate()
{
	OnUpdateCardsNum.Broadcast(CurrCards.Num());
}

void USJZGameManager::SortCardsInternel()
{
	if (Cards.Num()>0)
	{
		Cards.Sort([](ICardInterface&A,ICardInterface &B)
		{
			return A.GetPoint()<B.GetPoint();
		});
		for (int32 i = 0;i<Cards.Num();i++)
		{
			CardMap[GetTypeHash(Cards[i])] = i ;
		}
		UpdateAllCardsTransform();
	}
}

void USJZGameManager::AddSelectingCardInternel(int32 Hash, FCardSaveData& Data)
{
	SelectingCards.Add(Hash);
	SelectCardtoScore(Hash,Data);
	SelectCardChange.Broadcast(SelectingCards.IsEmpty());
	//HardCode--
	if (GetWorld()->GetSubsystem<UDialoageManager>()->GetLastIndex()==5)
	{
		GetWorld()->GetSubsystem<UDialoageManager>()->SetCanNextDialoage();
	}
}

void USJZGameManager::RemoveSelectingCardInternel(int32 Hash)
{
	SelectingCards.Remove(Hash);
	RemoveCardScore(Hash);
	SelectCardChange.Broadcast(SelectingCards.IsEmpty());
}

void USJZGameManager::PlayCardInternel()
{
	Destory = false;
	MaxCount = SelectingCards.Num();
	AttackCount .Set(MaxCount);
	UsedCardInternel();
}

void USJZGameManager::DiscardCardInternel()
{
	Destory = true;
	UsedCardInternel();
	if (GetWorld()->GetSubsystem<UDialoageManager>()->GetLastIndex()==9)
	{
		GetWorld()->GetSubsystem<UDialoageManager>()->SetCanNextDialoage();
	}
}


void USJZGameManager::UsedCardInternel()
{
	//SelectingCards.Sort([](const int32& A,const int32& B ){return A > B;});
	if (RemoveTimer.IsValid())
	{
		mWorld->GetTimerManager().UnPauseTimer(RemoveTimer);
	}
	mWorld->GetTimerManager().SetTimer(
		RemoveTimer,
		this,
		&USJZGameManager::RemoveCardOnce,
		0.1,
		true);
}

void USJZGameManager::RemoveCardOnce()
{
	for (auto& i : SelectingCards)
	{
		FVector NewPos;
		if (Destory)
		{
			NewPos = mSpawnData.DestoryPos;
		}
		else
		{
			NewPos = mSpawnData.PlayCenterPos;
			NewPos.Y += ((MaxCount+1)*0.5+-SelectingCards.Num())*mSpawnData.PlayDis;
			NewPos.Z  += 20-(SelectingCards.Num()*5);
		}
		RemoveCardInternel(i,Destory,NewPos);
		SelectingCards.Remove(i);
		return;
	};
	mWorld->GetTimerManager().PauseTimer(RemoveTimer);
	CardHashMap.Empty();
}

bool USJZGameManager::CurrCardCanSelectedInternel(int32 Hash, FCardSaveData& Data)
{
	if (Data.IgoreGroupRuler){return true;}
	for (auto& i : CardHashMap)
	{
		if (i.Value.IgoreGroupRuler){continue;}
		if (i.Value.Attack!=Data.Attack){return false;}
	}
	return true;
}

bool USJZGameManager::WillbeDeadInternel()
{
	UE_LOG(LogTemp,Error,TEXT("WillDisCordPoint = %d  EnemyAttack = %d"),WillDiscordPoint,EnemyData.CardData.Attack)
	return WillDiscordPoint<EnemyData.CardData.Attack;
};


void USJZGameManager::SelectCardtoScore(int32 Hash,FCardSaveData& CardData)
{
	CardHashMap.Emplace(Cards[CardMap[Hash]],CardData);
	WillDiscordPoint += CardData.Defense;
}

void USJZGameManager::RemoveCardScore(int32 Hash)
{
	WillDiscordPoint -= CardHashMap[Cards[CardMap[Hash]]].Defense;
	CardHashMap.Remove(Cards[CardMap[Hash]]);
}

void USJZGameManager::AttackOnceInternel(FCardSaveData& AttackData, const FString& FXName)
{
	AttackCount.Decrement();
	if (AttackData.CardType!=EnemyData.CardData.CardType)
	{
		EnemyData.CardData.Defense = EnemyData.CardData.Defense-AttackData.Attack-(AttackData.CardType==ECardType::Clubs?AttackData.Attack:0);
		OnEnemyBeAttack.Broadcast(FXName,EnemyData.CardData.Defense);
		if (AttackCount.GetValue()==0&&EnemyData.CardData.Defense<=0)
		{
			OnEnemyDead.Broadcast(EnemyData.CardData.Defense==0);
		}
		
	}
}

void USJZGameManager::CallEnemyActorDeadInternel()
{
	EnemyData.EnemyInterface->Dead();
}

void USJZGameManager::RegisterEnmeyDataInternel(TScriptInterface<IEnemyCardInterface> Enemy)
{
	check(Enemy.GetInterface());
	check(mSpawnData.EnemyDatatable)
	EnemyData = FEnemyData(FCardSaveData(),Enemy.GetInterface());
	NextBoss();
}

void USJZGameManager::BossCastInternel()
{
	CurrCards.Push(EnemyData.CastData);
	//:随机调用！！
	if (CurrCards.Num()>1)
	{
		int32 index = FMath::RandRange(0,CurrCards.Num()-2);
		Swap(CurrCards[index],CurrCards.Last());
	}
	UpdateCardsNumDelegate();
	EnemyData.EnemyInterface->ToPlayerGroup();
}

FCardSaveData& USJZGameManager::GetBossDataInternel()
{
	return EnemyData.CardData;
}

void USJZGameManager::SetTurnInernel()
{
	//check(OnChangeTurn.IsBound())
	OnChangeTurn.Broadcast(PlayerTurn);
}

void USJZGameManager::NextTurnInternel()
{
	WillDiscordPoint = 0;
	PlayerTurn = !PlayerTurn;
	OnToNextTurnPre.Broadcast(CurrTurn);
	SetTurn();
	CurrTurn++;
}

void USJZGameManager::ToPlayerTurnInternel()
{
	if (!PlayerTurn)NextTurn();
}

void USJZGameManager::ToEnemyTurninternel()
{
	if (PlayerTurn)NextTurn();
}

void USJZGameManager::NextBossInternel()
{
	ToPlayerTurn();
	if (StageEnemyCount== 0){StageEnemyCount=4;CurrStage++;}
	FString FontName = "Stage";
	FontName.AppendChar(CurrStage);
	FEnemyTableST* tEnemyData = mSpawnData.EnemyDatatable->FindRow<FEnemyTableST>(*FontName,"");//+CurrStage
	if (ensure(tEnemyData))
	{
		EnemyData.CardData.Attack = tEnemyData->CurrAttack;
		EnemyData.CardData.Defense = tEnemyData->CurrDefense;
		ECardType Type = BossCard.Pop();
		EnemyData.CardData.CardType = Type;
		EnemyData.EnemyInterface->initialCard(EnemyData.CardData);

		EnemyData.CastData = EnemyData.CardData;
		EnemyData.CastData.isBoss = true;
		InitialDelegate.Broadcast(EnemyData.CardData);
		StageEnemyCount--;
		RefreshCard.Broadcast();
		OnUpdateBossCard.Broadcast(BossCard.Num());
	}
}

void USJZGameManager::InitialTurnInternel()
{
	SetTurn();
}

void USJZGameManager::AddUsedCardTimer()
{
	if (AddUsedCount>0&&UsedCards.Num()<mSpawnData.MaxCardCount)
	{
		GetOneUsedCard();
		AddUsedCount--;
	}
	else
	{
		mWorld->GetTimerManager().PauseTimer(GetUsedCardTimer);
	}
}

void USJZGameManager::AddCardTimer()
{
	if (AddCount>0&&Cards.Num()<mSpawnData.MaxCardCount)
	{
		FCardSaveData Data;
		CreateCardData(Data);
		AddCard(Data);
		AddCount--;
	}
	else
	{
		mWorld->GetTimerManager().PauseTimer(GetCardTimer);
	}
}

void USJZGameManager::InitialJocker()
{
	JockerCard.Empty();
}

int32 USJZGameManager::RegisterJockerInternel(TScriptInterface<ICardInterface>& Jocker)
{
	int32 Hash = GetTypeHash(Jocker);
	JockerCard.Emplace(Hash,Jocker.GetInterface());
	FCardSaveData Data;
	JockerCard[Hash]->UsedCardInit(Hash,Data);
	return Hash;
}

void USJZGameManager::UseJockerInternel(int32 Hash)
{
	AddCardbyBuff(10);
	JockerCard[Hash]->UpdateTransform(FTransform(mSpawnData.PlayCenterPos));
}


