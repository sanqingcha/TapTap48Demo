// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SJZ/Framework/SJZGameManager.h"
#include "FunctionReflectionTool.generated.h"

/**
 * 
 */
UCLASS()
class P2PGAMEFRAMEWORK_API UFunctionReflectionTool : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	static USJZGameManager* GetSJZGameManager(UWorld* World){return World->GetSubsystem<USJZGameManager>();};
	UFUNCTION(BlueprintCallable)
	static void ClearTimer( UWorld* world,FTimerHandle Handle);
	UFUNCTION(BlueprintCallable)
	static void PauseTimer( UWorld* world,FTimerHandle Handle);
	UFUNCTION(BlueprintCallable)
	static void UnPauseTimer( UWorld* world,FTimerHandle Handle);
	UFUNCTION(BlueprintCallable)
	static void SetMaxFPS(float maxfps){	GEngine->SetMaxFPS(maxfps);}
	//UFUNCTION(BlueprintCallable)
	//static void SetScreenPercent(float Percent);
};
