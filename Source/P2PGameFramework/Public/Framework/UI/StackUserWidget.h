// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StackUserWidget.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnabled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDisabled);

UINTERFACE(Blueprintable)
class UStackUIInterface : public UInterface
{
	GENERATED_BODY()
};
class IStackUIInterface : public IInterface
{
	GENERATED_BODY()
	public:
	virtual void Enabled(bool ToTop) = 0;
	virtual void Disabled(bool isPop) = 0;

};



UCLASS()
class P2PGAMEFRAMEWORK_API UStackUserWidget : public UUserWidget , public IStackUIInterface
{
	GENERATED_BODY()
	public:
	UStackUserWidget(const FObjectInitializer& ObjectInitializer);
	
	virtual void Enabled(bool toTop) override;
	virtual void Disabled(bool isPop) override;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void PlayAnimEnabled() ;
	void PlayAnimEnabled_Implementation(){};
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void PlayAnimDisabled();
	void PlayAnimDisabled_Implementation(){};
	
	UFUNCTION(BlueprintCallable)
	void AnimPlayOverEnable(){};
	UFUNCTION(BlueprintCallable)
	void AnimPlayOverDisable(){};
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ESlateVisibility VisbilityInEnable = ESlateVisibility::Visible;
	
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnEnabled OnEnabledDelegate;
	UPROPERTY(BlueprintAssignable,BlueprintReadWrite)
	FOnDisabled OnDisabledDelegate;

	UPROPERTY(BlueprintReadWrite)
	bool isTop = false ;
};
