// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/JockerCard.h"

void AJockerCard::BeginPlay()
{
	Super::BeginPlay();
	isRemove = true;
	Hash =  GetWorld()->GetSubsystem<USJZGameManager>()->RegisterJocker(this);
}
