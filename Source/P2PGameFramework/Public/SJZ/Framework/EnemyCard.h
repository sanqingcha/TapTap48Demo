// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SJZ/Framework/CardActor.h"
#include "EnemyCard.generated.h"

/**
 * 
 */
UINTERFACE()
class UEnemyCardInterface : public UInterface
{
	GENERATED_BODY()
};

class IEnemyCardInterface
{
	GENERATED_BODY()
public:
	virtual void Dead() = 0;
	virtual void ToPlayerGroup() = 0;
	virtual void initialCard(FCardSaveData& Data) = 0;
};


UCLASS()
class P2PGAMEFRAMEWORK_API AEnemyCard : public ACardActor , public IEnemyCardInterface
{
	GENERATED_BODY()
	public:
	virtual void BeginPlay() override;

	virtual void Dead() override;
	virtual void ToPlayerGroup() override;
	virtual void initialCard(FCardSaveData& Data) override;

	virtual void toGroupOver() override;
public:
	UPROPERTY(EditAnywhere,Category="Config")
	FTransform SpawnTransform = FTransform();
	/**Pool*/
	UPROPERTY(EditAnywhere,Category="Config")
	FVector DeadPos = FVector();
	UPROPERTY(EditAnywhere,Category="Config")
	FVector PlayPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere,Category="Config")
	FVector PlayGroupPos = FVector::ZeroVector;
	UPROPERTY(EditAnywhere,Category="Config")
	FVector SpawnPos = FVector::ZeroVector;
	
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void SetVisBP(bool Vis);
	void SetVisBP_Implementation(bool Vis){};

protected:
	void SetVis(bool Vis);
	
	FCardSaveData CardData;
	bool isCast = false;
};
