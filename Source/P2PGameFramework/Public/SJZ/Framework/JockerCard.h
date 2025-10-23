// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SJZ/Framework/CardActor.h"
#include "JockerCard.generated.h"

/**
 * 
 */
UCLASS()
class P2PGAMEFRAMEWORK_API AJockerCard : public ACardActor
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;
protected:
	int32 Hash = 0;
};
