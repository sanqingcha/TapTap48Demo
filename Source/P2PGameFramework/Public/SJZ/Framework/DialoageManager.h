// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "DialoageManager.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FCallUIUpdateNext,FString,Dialoage,bool , NeedInteract);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCallOver);

USTRUCT(BlueprintType)
struct FDialoageData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Dialoage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool NeedCustom = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool NeedInteract = false;
};



UCLASS()
class P2PGAMEFRAMEWORK_API UDialoageManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void InitialManager(UPARAM(ref) TArray<FDialoageData>& inDialoages );

	void ResetTimer();
	
	void CheckDialoage();//Timer
	
	UPROPERTY(BlueprintAssignable)
	FCallUIUpdateNext CallUIUpdateNext;
	UPROPERTY(BlueprintAssignable)
	FCallOver CallOverDelegate;
	UFUNCTION(BlueprintCallable)
	void CallOverFunc(bool NeedCustom = true);
	
	UFUNCTION(BlueprintCallable)
	void CancleDialoageManager();

	UFUNCTION(BlueprintCallable)
	void SetCanNextDialoage(){CanCall = true;}

	UFUNCTION(BlueprintCallable)
	int32 GetLastIndex(){return LastIndex;}
	
	UFUNCTION(BlueprintCallable)
	void ForceDialoage(){CanCall = true,LastCallOver = true;};
	FTimerHandle Dialoager;
protected:
	bool InVaild = true;
	bool CanCall = false;
	bool LastCallOver = false;
	TArray<FDialoageData> Dialoages;
	FDialoageData LastDialoage;
	int32 LastIndex = 0;
};
