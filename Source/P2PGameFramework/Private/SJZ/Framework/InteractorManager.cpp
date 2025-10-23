// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/InteractorManager.h"

#include "SJZ/Framework/SJZGameManager.h"

void UInteractorManager::InitbaseData()
{
	GameManager =  GetWorld()->GetSubsystem<USJZGameManager>();
	check(GameManager);

	GameManager->OnChangeTurn.AddDynamic(this,&UInteractorManager::TurnChange);
	TurnChange(true);
	GameManager->SelectCardChange.AddDynamic(this,&UInteractorManager::SelectCardChange);
	SelectCardChange(true);
}



void UInteractorManager::UseCard()
{
	if (!PlayerTurn){return;}
	if (GameManager->SelectCardisEmpty())
	{
		GameManager->NextTurn();
	}
	else
	{
		GameManager->PlayCard();
		GameManager->NextTurn();
	}
}

void UInteractorManager::ThrowCard()
{
	if (PlayerTurn){return;}
	if (GameManager->WillbeDead())
	{
		if (haveTips)
		{
			//OnLoss.Broadcast();
		}
	}
	else
	{
		GameManager->DiscardCard();
		GameManager->NextTurn();
	}
}

void UInteractorManager::TurnChange(bool isPlayerTurn)
{
	PlayerTurn = isPlayerTurn;
	haveTips = true;
}

void UInteractorManager::SelectCardChange(bool isEmpty)
{
	if (isEmpty==noSeelctCard){return;}
	noSeelctCard = isEmpty;
	if (PlayerTurn){}
}
