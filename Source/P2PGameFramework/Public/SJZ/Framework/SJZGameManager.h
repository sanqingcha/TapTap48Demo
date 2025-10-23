// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SJZGameManager.generated.h"

/**
 * 
 */


USTRUCT(BlueprintType)
struct FEnemyTableST : public FTableRowBase 
{ 
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadOnly,DisplayName ="Stage")
	int32 CurrStage = 0;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,DisplayName ="Attack")
	int32 CurrAttack = 0;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,DisplayName ="Defense")
	int32 CurrDefense = 0;
};

USTRUCT(BlueprintType)
struct FCardIfoST : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite,DisplayName ="Card")
	UTexture2D * CardTex = nullptr;
};



USTRUCT(BlueprintType)
struct FCardsManagerInitData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector CenterPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CardBorder = 1000.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CardDis = 150.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHigh = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HighStep = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleStep = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector SpawnPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator SpawnRotator = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector PlayCenterPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DestoryPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PlayDis = 250.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxCardCount = 8;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> CardClass = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* GetCardSound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* EnemyDatatable = nullptr;
};


UENUM(BlueprintType)
enum class ECardType : uint8
{
	None = 0,
	Spades = 1,
	Hearts  =2,
	Clubs = 3,
	Diamonds = 4
};

USTRUCT(BlueprintType)
struct FCardSaveData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ECardType CardType = ECardType::None;
	UPROPERTY(EditAnywhere, BlueprintReadWrite,DisplayName = "isPet")
	bool IgoreGroupRuler = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite,DisplayName = "CardPoint_Attack")
	int32 Attack = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite,DisplayName = "Heath_Defense")
	int32 Defense = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite,DisplayName = "BossCast")
	bool isBoss = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyBeAttack,FString,FXName,int32 , Defense);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDead,bool ,isZero);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyAttack,FString,FXName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReduceAttack,int32, AttackValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntialEnemy,FCardSaveData ,CardData);



DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChangeTurn,bool,isPlayerTurn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSelectCardChange,bool,isEmpty);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToNextTurnPre , int32 ,CurrTurn);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateCardsNum , int32 ,Num);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateBossCardNum,int32,Num);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateUsedCardNum,int32,Num);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRefreshCard);

UCLASS()
class P2PGAMEFRAMEWORK_API USJZGameManager : public UWorldSubsystem
{
	GENERATED_BODY()
	/****-----------------------------外部接口----------------------------------------------------*/
public:
	/***初始化卡片排列信息*/
	UFUNCTION(BlueprintCallable)
	void IntialManagerInCurrWorld(FCardsManagerInitData Data){InitialManagerInCurrWorldInternel(Data);};
	/***红心：从棋牌区拿牌*/
	UFUNCTION(BlueprintCallable)
	void GetUsedCard(int32 Count){GetUsedCard_Internel(Count);};
	/***方块：摸牌*/
	UFUNCTION(BlueprintCallable)
	void AddCardbyBuff(int32 Count){AddCardbyBuff_Internel(Count);};
	/***黑桃：减boss攻击*/
	UFUNCTION(BlueprintCallable)
	void ReduceEnemyAttack(int32 ReduceAttack){ReduceEnemyAttack_Internel(ReduceAttack);};
	/***梅花双倍伤害*/
	/**直接在调用减伤的时候判断计算*/
	/***拖拽跟随接口*/
	UFUNCTION(BlueprintCallable)
	void PressedCard(int32 Hash){PressedCardInternel(Hash);}
	UFUNCTION(BlueprintCallable)
	void ReleasedCard(int32 Hash){ReleasedCardInternel(Hash);}
	/**整理卡牌*/
	UFUNCTION(BlueprintCallable)
	void SortCards(){SortCardsInternel();}
	/**添加选择卡牌Hash到暂存区，便于出牌逻辑处理*/
	UFUNCTION(BlueprintCallable)
	void AddSelectingCard(int32 Hash,FCardSaveData& Data){AddSelectingCardInternel(Hash,Data);};
	UFUNCTION(BlueprintCallable)
	void RemoveSelectingCard(int32 Hash){RemoveSelectingCardInternel(Hash);};
	/**出牌*/
	UFUNCTION(BlueprintCallable)
	void PlayCard(){PlayCardInternel();};
	/**弃牌*/
	UFUNCTION(BlueprintCallable)
	void DiscardCard(){DiscardCardInternel();};
	/**判断当前是否右牌被选择*/
	UFUNCTION(BlueprintCallable)
	bool SelectCardisEmpty(){return SelectCardisEmptyInternel();}
	/**检查能不能继续选牌*/
	UFUNCTION(BlueprintCallable)
	bool CurrCardCanSelected(int32 Hash,FCardSaveData& Data){return CurrCardCanSelectedInternel(Hash,Data);};
	UFUNCTION(BlueprintCallable)
	bool WillbeDead(){return WillbeDeadInternel();};
	/**在卡牌销毁时调用*/
	UFUNCTION(BlueprintCallable)
	void AttackOnce(UPARAM(ref) FCardSaveData& AttackData,const FString& FXName){AttackOnceInternel(AttackData,FXName);};
	UFUNCTION(BlueprintCallable)
	void CallEnemyActorDead(){CallEnemyActorDeadInternel();};
	UFUNCTION(BlueprintCallable)
	void RegisterEnmeyData(TScriptInterface<IEnemyCardInterface> Enemy){RegisterEnmeyDataInternel(Enemy);};
	UFUNCTION(BlueprintCallable)
	void BossCast(){BossCastInternel();};
	UFUNCTION(BlueprintCallable)
	FCardSaveData& GetBossData(){return GetBossDataInternel();};
	UFUNCTION(BlueprintCallable)
	void SetTurn(){SetTurnInernel();};
	UFUNCTION(BlueprintCallable)
	void NextTurn(){NextTurnInternel();};
	UFUNCTION(BlueprintCallable)
	void ToPlayerTurn(){ToPlayerTurnInternel();};
	UFUNCTION(BlueprintCallable)
	void ToEnemyTurn(){ToEnemyTurninternel();};
	UFUNCTION(BlueprintCallable)
	void NextBoss(){NextBossInternel();};
	UFUNCTION(BlueprintCallable)
	void InitialTurn(){InitialTurnInternel();};
	UFUNCTION(BlueprintCallable)
	bool isPlayerTurnNow(){return isPlayerTurnNowInternel();}
	UFUNCTION(BlueprintCallable)
	int32 RegisterJocker(TScriptInterface<ICardInterface> Jocker){return RegisterJockerInternel(Jocker);};
	UFUNCTION(BlueprintCallable)
	void UseJocker(int32 Hash){UseJockerInternel(Hash);};
	
	/***/
	void AddUsedCard(FCardSaveData& Data){AddUsedCardInternel(Data);}
	
	/****-----------------------------------待处理------------------------------------*/
	/**卡牌数据申请，一副牌只有52张需要根据这些来生成新卡牌*/
	bool CreateCardData(FCardSaveData& Data);



/****-----------------------------------委托------------------------------------------------------------------*/
	/**卡牌数量更新调用*/
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnUpdateCardsNum OnUpdateCardsNum;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnUpdateBossCardNum OnUpdateBossCard;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnUpdateUsedCardNum OnUpdateUsedCard;
	/**选择以及放下卡牌时调用，主要用于增加按钮状态（选择/跳过）细节*/
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnSelectCardChange SelectCardChange;
	/**刷新卡牌状态，在boss卡牌花色和玩家卡牌一致时给卡牌刷新下状态*/
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FRefreshCard RefreshCard;
	/**Boss状态通知，主要用于特效表现通知*/
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnEnemyAttack OnEnemyAttack;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnEnemyBeAttack OnEnemyBeAttack;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnEnemyDead OnEnemyDead;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnReduceAttack OnReducceAttack;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnIntialEnemy InitialDelegate;
	/**回合切换委托通知*/
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnChangeTurn OnChangeTurn;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnToNextTurnPre OnToNextTurnPre;
	
	/****-----------------------------初始化manager信息-----------------------------------------------------*/
private:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	/**初始化卡片排列信息*/
	void InitialManagerInCurrWorldInternel(FCardsManagerInitData& Data);
	/**洗牌*/
	void InitialCardGroup();
	void InitialEnemyGroup();
/****----------------------------------内部-------------------------------------------------------*/
/***TempData*/
	FCardsManagerInitData mSpawnData;
	UWorld* mWorld = nullptr;
	FTimerManager* mTimerManager = nullptr;
	
	TMap<int32, int32> CardMap;
	/**存储分数*/
	TMap<ICardInterface*,FCardSaveData>CardHashMap;
	TMap<int32,ICardInterface*> JockerCard;
	TArray<class ICardInterface*> Cards;
	TArray<FCardSaveData> CurrCards;
	TArray<FCardSaveData> UsedCards;
	TArray<ECardType> BossCard;
	/**SelectingCheck*/
	TSet<int32> SelectingCards;
	
	struct FCardMoveData
	{
		class ICardInterface* CurrFollowCard = nullptr;
		int32 Hash = INT32_MAX;
		int32 Index = -1;
		bool isInVaild(){return Index == -1||Hash==INT32_MAX||CurrFollowCard==nullptr;};
	};
	
	FCardMoveData CurrFollowCard;
	FTimerHandle FollowHandle;
	FTimerHandle RemoveTimer;
	FTimerHandle GetUsedCardTimer;
	FTimerHandle GetCardTimer;
	
	bool Destory = false;
	bool PlayerTurn = true;
	
	FThreadSafeCounter AttackCount = 0;
	int32 MaxCount = 0;
	int32 WillDiscordPoint = 0;
	int32 CurrTurn = 0;
	int32 MaxTrun = 12;
	int32 StageEnemyCount = 4;
	int32 AddUsedCount = 0;
	int32 AddCount = 0;
	
	TCHAR CurrStage = '1';
	struct FEnemyData
	{
		
		FCardSaveData CardData;
		IEnemyCardInterface* EnemyInterface;
		FCardSaveData CastData;
	};
	FEnemyData EnemyData;


	
/***内部函数*/
	void GetUsedCard_Internel(int32 Count);
	void AddCardbyBuff_Internel(int32 Count);
	void ReduceEnemyAttack_Internel(int32 ReduceAttack);
	void AddUsedCardInternel(FCardSaveData& Data);
	void GetOneUsedCard();
	void PressedCardInternel(int32 Hash);
	void ReleasedCardInternel(int32 Hash);
	void StartFollowMouse();
	void EndFollowMouse();
	void UpdateTransformOnPressed();
	void CheckNeedSwap(FVector&NewPos);
	/**注册卡牌到管理器，返回一个对应的哈希值*/
	int32 AddCard(FCardSaveData& Data);
	void UpdateAllCardsTransform();
	/**按索引计算每个卡牌位置*/
	FTransform GetCardTransformByIndex(int32 Index, bool isEven,int32 HalfCount,bool HaveFull,float FullDis);
	int32 AddCardInternel(const TSubclassOf<AActor>& CardClass,FCardSaveData& Data);
	void RemoveCardInternel(const int32 &Hash,bool isdestory,const FVector& Pos = FVector::ZeroVector);
	void UpdateCardsNumDelegate();
	void SortCardsInternel();
	void AddSelectingCardInternel(int32 Hash,FCardSaveData& Data);
	void RemoveSelectingCardInternel(int32 Hash);
	void PlayCardInternel();
	void DiscardCardInternel();
	bool SelectCardisEmptyInternel(){return SelectingCards.IsEmpty();}
	void UsedCardInternel();
	void RemoveCardOnce();
	bool CurrCardCanSelectedInternel(int32 Hash,FCardSaveData& Data);
	bool WillbeDeadInternel();
	void SelectCardtoScore(int32 Hash,FCardSaveData& CardData);
	void RemoveCardScore(int32 Hash);
	void AttackOnceInternel(FCardSaveData& AttackData,const FString& FXName);
	void CallEnemyActorDeadInternel();
	
//敌人行为委托
	void RegisterEnmeyDataInternel(TScriptInterface<IEnemyCardInterface> Enemy);
	void BossCastInternel();
	FCardSaveData& GetBossDataInternel(); 
	void SetTurnInernel();
	void NextTurnInternel();
	void ToPlayerTurnInternel();
	void ToEnemyTurninternel();
	void NextBossInternel();
	void InitialTurnInternel();
	bool isPlayerTurnNowInternel(){return PlayerTurn;}
	void AddUsedCardTimer();
	void AddCardTimer();
	void InitialJocker();
	int32 RegisterJockerInternel(TScriptInterface<ICardInterface>& Jocker);
	void UseJockerInternel(int32 Hash);
	
};
