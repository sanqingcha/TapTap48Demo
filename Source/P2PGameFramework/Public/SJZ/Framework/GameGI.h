// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DialoageManager.h"
#include "Engine/GameInstance.h"
#include "GameGI.generated.h"

/**
 * 
 */
UCLASS()
class P2PGAMEFRAMEWORK_API UGameGI : public UGameInstance
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	bool CheckHaveDialoage() {return HaveDialoage;};

	UFUNCTION(BlueprintCallable)
	void SetHaveDialoage(bool Have)
	{
		HaveDialoage = Have;
		if (!HaveDialoage)
		{
			GetWorld()->GetSubsystem<UDialoageManager>()->CancleDialoageManager();
		}
		else
		{
			GetWorld()->GetSubsystem<UDialoageManager>()->ResetTimer();
		}
	};
protected:
	bool HaveDialoage = true;
};
