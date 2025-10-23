// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/UI/StackUImanager.h"

int32 UStackUImanager::PushUI(TScriptInterface<IStackUIInterface> PushUI)
{
	check(PushUI)
	if (UIs.Num()!=0)
	{
		UIs.Last()->Disabled(false);
	}
	PushUI->Enabled(false);
	return UIs.Emplace(PushUI);
}

bool UStackUImanager::PopUI()
{
	if (UIs.Num()!=0)
	{
		UIs.Last()->Disabled(true);
		UIs.Pop();
		if (UIs.Num()>0)
		{
			UIs.Last()->Enabled(true);
		}
		return true;
	}
	return false;
}

void UStackUImanager::PopAllUI(bool PopBac)
{
	while (PopUI()){}
	if (PopBac)
	{
		BacUI->Disabled(true);
	}
}

void UStackUImanager::ReSetBackground(TScriptInterface<IStackUIInterface> PushUI)
{
	if (PushUI==BacUI){return;}
	if (BacUI.GetInterface()!=nullptr)
	{
		BacUI->Disabled(true);
	}
	BacUI = PushUI;
	BacUI->Enabled(false);
}
