// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/EnemyCard.h"

#include "Components/WidgetComponent.h"


void AEnemyCard::BeginPlay()
{
	Super::BeginPlay();
	//GetWorld()->GetSubsystem<USJZGameManager>()->
	EnemyClass = true;
}

void AEnemyCard::Dead()
{
	SetActorLocation(SpawnPos);
	SetVis(false);
	GetWorld()->GetSubsystem<USJZGameManager>()->NextBoss();
}

void AEnemyCard::ToPlayerGroup()
{
	isCast = true;
	NewTransform.SetLocation(PlayGroupPos);
	UpdateTransform();
}

void AEnemyCard::initialCard(FCardSaveData& Data)
{
	SetVisBP(true);
	SetActorLocation(SpawnPos);
	CardUIComponent->SetRelativeRotation(FRotator(89.000000,178.000000,0));
	UpdateScale = 0.2;
	isCast = false;
	CardData = Data;
	FTransform tNewTransform = FTransform();
	tNewTransform.SetLocation(PlayPos);
	tNewTransform.SetRotation(FRotator(0,0,180).Quaternion());
	haveRotator = false;
	UpdateTransform(tNewTransform);
	
}

void AEnemyCard::toGroupOver()
{
	if (!isCast){return;}
	SetVis(false);
	
	GetWorld()->GetSubsystem<USJZGameManager>()->NextBoss();
}


void AEnemyCard::SetVis(bool Vis)
{
	SetActorLocation(DeadPos);
	SetVisBP(Vis);
}
