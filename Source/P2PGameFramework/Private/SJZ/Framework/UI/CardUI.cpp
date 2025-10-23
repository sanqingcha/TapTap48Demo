// Fill out your copyright notice in the Description page of Project Settings.


#include "SJZ/Framework/UI/CardUI.h"

#include "SJZ/Framework/DialoageManager.h"

void UCardUI::CallAttack()
{
	if (isWillDiscord){return;}
	GetWorld()->GetSubsystem<USJZGameManager>()->AttackOnce(CardData,"");
	UE_LOG(LogTemp,Error,TEXT("CardPoint %d: + AttackOnce"),CardData.Attack)
}

void UCardUI::beUse()
{
	if (GetWorld()->GetSubsystem<UDialoageManager>()->GetLastIndex()==6)
	{
		GetWorld()->GetSubsystem<UDialoageManager>()->SetCanNextDialoage();
	}

	
	USJZGameManager* Manager =  GetWorld()->GetSubsystem<USJZGameManager>();
	Manager->AddUsedCard(CardData);
	if (isWillDiscord){return;}
	switch (CardData.CardType)
	{
		
		case ECardType::Spades:
			{
				Manager->ReduceEnemyAttack(CardData.Attack);
				break;
			}
		case ECardType::Hearts:
			{
				Manager->GetUsedCard(CardData.Attack);
				break;
			}
		case ECardType::Clubs:
			{
				break;
			}
		case ECardType::Diamonds:
			{
				Manager->AddCardbyBuff(CardData.Attack);
				break;
			}
	}
}

void UCardUI::CardInit( int32 Hash,FCardSaveData& Data)
{
	mHash = Hash;
	CardData = Data;
	if (CardData.Defense==1){CardData.IgoreGroupRuler = true;}
	InitBP();
}

void UCardUI::UpdateFaceTex(bool isForward)
{
	UpdateTex(isForward);
	UE_LOG(LogTemp,Error,TEXT("UpdateFace"))
}

