// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UI/CardUI.h"
#include "CardActor.generated.h"

UINTERFACE(BlueprintType)
class UCardInterface : public UInterface
{
	GENERATED_BODY()
};

class ICardInterface
{
	GENERATED_BODY()
public:
	virtual void NeedRemove(bool isDestory,const FVector& TargetPos = FVector::ZeroVector) = 0;
	virtual void UpdateTransform(const FTransform& Transform) = 0;
	virtual void SetPressedState(bool Pressed) = 0;
	virtual FVector GetCardPos() = 0;
	virtual void SetPos(FVector& NewPos) = 0;
	virtual void SetHash(int32 Hash) = 0;
	virtual int32 GetPoint() = 0;
	virtual void UsedCardInit(int32 Hash,FCardSaveData& Data) = 0;
	//virtual void ForceSetRemove() = 0;
};


UCLASS()
class P2PGAMEFRAMEWORK_API ACardActor : public AActor , public ICardInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACardActor();
	
	UPROPERTY(EditAnywhere)
	USceneComponent* CardRoot;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CardVisualize")
	class UWidgetComponent* CardUIComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CardVisualize")
	TSubclassOf<UUserWidget> CardUIClass;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CardVisualize")
	FTransform DestoryTransform;
	
	virtual void NeedRemove(bool isDestory,const FVector& TargetPos = FVector::ZeroVector) override;
	virtual void UpdateTransform(const FTransform& Transform);
	virtual void SetPressedState(bool Pressed) override {isPressed=Pressed;};
	virtual FVector GetCardPos() override{return GetActorLocation();};
	virtual void SetPos(FVector& NewPos) override {SetActorLocation(NewPos);};
	virtual void SetHash(int32 Hash) override{mHash = Hash;}
	virtual int32 GetPoint() override;
	virtual void UsedCardInit(int32 Hash,FCardSaveData& Data) override;
	virtual void toGroupOver(){check(0);};
	//virtual void ForceSetRemove() override{isRemove = true;};
	
	UPROPERTY(BlueprintReadOnly)
	int32 mHash = 0; //每张卡片的唯一标识----ID
protected:
	bool isPressed = false;//判断是否正在被拖拽,防止被意外更新
	bool EnemyClass = false;
public:
	void UpdateTransform();
	virtual void UpdateActorTransform();
	
	UFUNCTION(BlueprintCallable)
	void TransformUpdateOver();
	UFUNCTION(BlueprintNativeEvent,Category="CardVisualize")
	void UpdateOverBP();
	void UpdateOverBP_Implementation(){};
	
	UPROPERTY(EditAnywhere,Category="SJZGameManager")
	UCurveFloat* CurveFloat;
	UPROPERTY(EditAnywhere,Category="SJZGameManager")
	float AnimPlayScale = 1.f;
	UPROPERTY(EditAnywhere,Category="SJZGameManager")
	UCurveFloat* RotatorCurve;
	UPROPERTY(EditAnywhere,Category="SJZGameManager")
	float RotatorScale = 10.f;
	
	UFUNCTION(BlueprintCallable)
	void CallAttack(){CardUIInterface->CallAttack();};
	UPROPERTY(BlueprintReadOnly,Category="SJZGameManager")
	bool Destory = false;
	bool isRemove = false;

	UFUNCTION(BlueprintCallable)
	void CallbeUsed();
protected:
	FTransform NewTransform;
	FTimerHandle MoveTimer;
	UWorld* mWorld = nullptr;
	float LerpValue = 0.0f;
	float AddtiveYaw = 0.0f;
	class ICardUIInterface* CardUIInterface = nullptr;
	float UpdateScale = 1.0f;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void UpdateUITex();
	bool haveRotator = false;
public:
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void UpdateUIFace();
	void UpdateUIFace_Implementation(){};

	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void DeadDelegateCall();
	void DeadDelegateCall_Implementation(){};
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
