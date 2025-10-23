// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/UI/StackUserWidget.h"


UStackUserWidget::UStackUserWidget(const FObjectInitializer& ObjectInitializer):
Super(ObjectInitializer)
{
	OnEnabledDelegate.AddDynamic(this,&UStackUserWidget::AnimPlayOverEnable);
	OnDisabledDelegate.AddDynamic(this,&UStackUserWidget::AnimPlayOverDisable);
}

void UStackUserWidget::Enabled(bool ToTop)
{
	if (OnEnabledDelegate.IsBound())
	{
		OnEnabledDelegate.Broadcast();
	}
	if (ToTop)
	{
		SetVisibility(VisbilityInEnable);
		return;
	}
	PlayAnimDisabled();
	AddToViewport();
	isTop = true;
}

void UStackUserWidget::Disabled(bool isPop)
{
	if (OnDisabledDelegate.IsBound())
	{
		OnDisabledDelegate.Broadcast();	
	}
	if (isPop)
	{
		RemoveFromParent();
		return;
	}
	PlayAnimDisabled();
	SetVisibility(ESlateVisibility::Hidden);
}
