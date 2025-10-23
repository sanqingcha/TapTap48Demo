// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/DialoageManager.h"

#include "SJZ/Framework/GameGI.h"

void UDialoageManager::InitialManager(TArray<FDialoageData>& inDialoages )
{
	Dialoages = inDialoages;
	UGameInstance* Instance = GetWorld()->GetGameInstance();
	if (!Instance){return;}
	if (!Cast<UGameGI>(Instance)->CheckHaveDialoage()){return;};
	GetWorld()->GetTimerManager().SetTimer(
		Dialoager,
		this,
		&UDialoageManager::CheckDialoage,
		0.5,
		true
		);
}

void UDialoageManager::ResetTimer()
{
	GetWorld()->GetTimerManager().SetTimer(
	Dialoager,
	this,
	&UDialoageManager::CheckDialoage,
	0.5,
	true
	);
}

void UDialoageManager::CheckDialoage()
{
	if ((CanCall&&LastCallOver))
	{
		CanCall = false;
		LastCallOver = false;
		if (Dialoages.IsEmpty()){return;}
		LastDialoage = Dialoages.Pop();
		LastIndex++;
		CallUIUpdateNext.Broadcast(LastDialoage.Dialoage,LastDialoage.NeedInteract);
	}
}

void UDialoageManager::CallOverFunc(bool NeedCustom)
{
	if (Dialoages.Num() > 0)
	{
		if (LastDialoage.NeedCustom)
		{
			CanCall = true;
		}
		LastCallOver = true;
	}
};
	
void UDialoageManager::CancleDialoageManager()
{
	InVaild = false;
	GetWorld()->GetTimerManager().ClearTimer(Dialoager);
}
