// Fill out your copyright notice in the Description page of Project Settings.
 

#include "FunctionReflectionTool.h"

void UFunctionReflectionTool::ClearTimer(UWorld*world, FTimerHandle Handle)
{
	world->GetTimerManager().ClearTimer(Handle);
}

void UFunctionReflectionTool::PauseTimer(UWorld* world, FTimerHandle Handle)
{
	world->GetTimerManager().PauseTimer(Handle);
}

void UFunctionReflectionTool::UnPauseTimer(UWorld* world, FTimerHandle Handle)
{
	world->GetTimerManager().UnPauseTimer(Handle);
}

/*void UFunctionReflectionTool::SetScreenPercent(float Percent)
{
	IConsoleManager& ConsoleManager = IConsoleManager::Get();
	IConsoleVariable* ScreenPercentageCVar = ConsoleManager.FindConsoleVariable(TEXT("r.ScreenPercentage"));
	if (ScreenPercentageCVar)
	{
		ScreenPercentageCVar->Set(Percent);
		
	}
}*/
