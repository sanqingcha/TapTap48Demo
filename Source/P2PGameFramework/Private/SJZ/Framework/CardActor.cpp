// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ\Framework\CardActor.h"

#include "Components/WidgetComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "SJZ/Framework/UI/CardUI.h"

// Sets default values
ACardActor::ACardActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CardRoot = CreateDefaultSubobject<USceneComponent>("CardRoot");
	SetRootComponent(CardRoot);
	CardUIComponent = CreateDefaultSubobject<UWidgetComponent>("CardUI");
	//CardUIComponent->SetWidgetClass(CardUIClass);
	CardUIComponent->SetupAttachment(RootComponent);
}

void ACardActor::NeedRemove(bool isDestory,const FVector& TargetPos)
{
	if (isDestory){CardUIInterface->WillDiscord();}
	isRemove = true;
	Destory = isDestory;
	UpdateTransform(FTransform(TargetPos));
}

void ACardActor::UpdateTransform(const FTransform& Transform)
{
	if (isPressed){return;}
	if (GetActorLocation()==Transform.GetLocation()){return;}
	
	NewTransform = Transform;
	//NewTransform.SetRotation((NewTransform.Rotator()+FRotator(0,0,180)).Quaternion());
	
	//UE_LOG(LogTemp,Error,TEXT(" Pos = %s"),*Transform.GetLocation().ToString())
	UpdateTransform();
}

int32 ACardActor::GetPoint()
{
	return CardUIInterface->GetPoint();
}

void ACardActor::UsedCardInit(int32 Hash,FCardSaveData& Data)
{
	UE_LOG(LogTemp,Error,TEXT("This = %s"),*this->GetName())
	check(this)
	
	CardUIInterface->CardInit(Hash,Data);
}

void ACardActor::UpdateTransform()
{
	check(mWorld);
	LerpValue = 0.f;
	if (MoveTimer.IsValid())
	{
		mWorld->GetTimerManager().UnPauseTimer(MoveTimer);
		return;
	}
	mWorld->GetTimerManager().SetTimer(
		MoveTimer,
		this,
		&ACardActor::UpdateActorTransform,
		0.02/AnimPlayScale,
		true
	);
	
}

void ACardActor::UpdateActorTransform()
{
	do
	{
		if (LerpValue < 0.95f)
		{
			SetActorTransform(UKismetMathLibrary::TLerp(GetActorTransform(),NewTransform,CurveFloat->GetFloatValue(LerpValue)));
			bool MoveToLeft = NewTransform.GetLocation().Y-GetActorLocation().Y<=0.f;
			AddtiveYaw = RotatorScale*RotatorCurve->GetFloatValue(LerpValue)*(MoveToLeft?-1:1);
			SetActorRotation(GetActorRotation()+FRotator(0,AddtiveYaw,0)); 
			LerpValue += mWorld->GetDeltaSeconds()*UpdateScale;
			break;
		}
		mWorld->GetTimerManager().PauseTimer(MoveTimer);

		
		
		if (EnemyClass){toGroupOver();}
		
		if (!isRemove){break;}
		TransformUpdateOver();
	}while(false);
	
	if (!haveRotator)
	{
		FRotator tNewRotator =  FMath::Lerp(GetActorRotation().Quaternion(),NewTransform.Rotator().Quaternion(),CurveFloat->GetFloatValue(LerpValue)).Rotator();
		if (tNewRotator.Roll>89.9)
		{
			UE_LOG(LogTemp,Error,TEXT("InRotator = %s"),*tNewRotator.ToString());
			UE_LOG(LogTemp,Error,TEXT("InNewRotator = %s"),*NewTransform.GetRotation().Rotator().ToString());
			UpdateUITex();
			haveRotator = true;
		}
	}
}

void ACardActor::TransformUpdateOver()
{
	if (!Destory)
	{
		CallAttack();
	}
	UpdateOverBP();
}

void ACardActor::CallbeUsed()
{
	if (Destory)
	{
		CardUIInterface->AddUsed();
		return;
	}
	CardUIInterface->beUse();
}

// Called when the game starts or when spawned
void ACardActor::BeginPlay()
{
	Super::BeginPlay();
	mWorld = GetWorld();

	CardUIInterface = Cast<ICardUIInterface>(CardUIComponent->GetWidget());
	check(CardUIInterface);

	
	CardUIInterface->SetOwnerHash( GetTypeHash(Cast<ICardInterface>(this)));
}

void ACardActor::UpdateUITex()
{
	UpdateUIFace();
	CardUIInterface->UpdateFaceTex(true);
	
}

// Called every frame
void ACardActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

