// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "InteractorManager.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLoss);


UCLASS()
class P2PGAMEFRAMEWORK_API UInteractorManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void InitbaseData();

	UFUNCTION(BlueprintCallable)
	void UseCard();
	UFUNCTION(BlueprintCallable)
	void ThrowCard();

	UFUNCTION()
	void TurnChange(bool isPlayerTurn);
	UFUNCTION()
	void SelectCardChange(bool isEmpty);

	UPROPERTY(BlueprintAssignable)
	FOnLoss OnLoss;
	
	
protected:
	class USJZGameManager* GameManager = nullptr;
	bool PlayerTurn = false;
	bool haveTips = false;
	bool noSeelctCard = false;
	
};
