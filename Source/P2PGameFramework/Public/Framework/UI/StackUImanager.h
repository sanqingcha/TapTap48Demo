// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StackUserWidget.h"
#include "Subsystems/WorldSubsystem.h"
#include "StackUImanager.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_DELEGATE(FOnPushUI);
DECLARE_DYNAMIC_DELEGATE(FOnPopUI);
DECLARE_DYNAMIC_DELEGATE(FOnUpdateUI);

UCLASS()
class P2PGAMEFRAMEWORK_API UStackUImanager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	int32 PushUI(TScriptInterface<IStackUIInterface> PushUI);
	UFUNCTION(BlueprintCallable)
	bool PopUI();
	UFUNCTION(BlueprintCallable)
	void PopAllUI(bool PopBac);

	UFUNCTION(BlueprintCallable)
	bool HaveUI(){return  UIs.Num() > 0;};
	
	UFUNCTION(BlueprintCallable)
	void ReSetBackground(TScriptInterface<IStackUIInterface> PushUI);
	TArray<TScriptInterface<IStackUIInterface>> UIs;
	TScriptInterface<IStackUIInterface> BacUI = nullptr ;

	UFUNCTION(BlueprintCallable)
	static UStackUImanager* GetStackUImanagerRef(UWorld* world){return world->GetSubsystem<UStackUImanager>();}
};
