// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HairStrandsInterface.h"
#include "Blueprint/UserWidget.h"
#include "SJZ/Framework/SJZGameManager.h"
#include "CardUI.generated.h"

/**
 * 
 */
UINTERFACE(BlueprintType)
class UCardUIInterface : public UInterface
{
	GENERATED_BODY()
};

class ICardUIInterface
{
	GENERATED_BODY()
public:
	virtual void SetOwnerHash(int32 Hash) = 0;
	virtual void CallAttack() = 0;
	virtual int32 GetPoint() = 0;
	virtual void beUse() = 0;
	virtual void CardInit(int32 Hash,FCardSaveData& Data) = 0;
	virtual void UpdateFaceTex(bool isForward) = 0;
	virtual void WillDiscord() = 0;
	virtual void AddUsed() = 0;
};


UCLASS()
class P2PGAMEFRAMEWORK_API UCardUI : public UUserWidget , public ICardUIInterface
{
	GENERATED_BODY()
	public:
	virtual void SetOwnerHash(int32 Hash) override{mHash = Hash;};
	virtual void CallAttack() override;
	virtual int32 GetPoint() override{return CardData.Attack;};
	virtual void beUse() override;
	virtual void CardInit(int32 Hash,FCardSaveData& Data) override;
	virtual void UpdateFaceTex(bool isForward) override;
	virtual void WillDiscord() override{isWillDiscord = true;};
	virtual void AddUsed() override
	{
		USJZGameManager* Manager =  GetWorld()->GetSubsystem<USJZGameManager>();
		Manager->AddUsedCard(CardData);
	};
protected:
	bool isWillDiscord = false;	
public:
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void UpdateTex(bool isForward);
	void UpdateTex_Implementation(bool isForward){};
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void InitBP();
	void InitBP_Implementation(){};
	
	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	FCardSaveData CardData;
	UPROPERTY(BlueprintReadOnly)
	int32 mHash = INT32_MAX;
};
