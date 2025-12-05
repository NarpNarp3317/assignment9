// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/Game/Multi_GameModeBase.h"

#include "EngineUtils.h"
#include "Instance/Subsystems/MultiChatSubsystem.h"
#include "NumbBaseball/Game/Multi_GameStateBase.h"
#include "NumbBaseball/ManagerComps/PC_MultiChatComponent.h"
#include "NumbBaseball/Player/Controller/Multi_PlayerController.h"
#include "NumbBaseball/Player/Multi_PlayerState.h"

#include "Debug/LogCategories.h"

//Define
DEFINE_LOG_CATEGORY(GameMode_Log);

AMulti_GameModeBase::AMulti_GameModeBase()
{
	UE_LOG(Lifecycle_Log, Log, TEXT("AMulti_GameModeBase constructed"));//lifecycle check
}

void AMulti_GameModeBase::BeginPlay()
{
	Super::BeginPlay();
}

//======== LogIn & LogOut PC Management ==============================================================================//
#pragma region LogIn LogOut

void AMulti_GameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	AMulti_PlayerController* PlayerController;
	AMulti_PlayerState* MultPlayerState;
	UMultiChatSubsystem* MultiChatSub;
	
	if (!GetInfoForLogState(NewPlayer,PlayerController, MultPlayerState, MultiChatSub ))
	{
		//error, requirements failed
		return;
	}
	
	EveryPlayerController.Add(PlayerController);
	uint8 PlayerID=EveryPlayerController.Num();
	MultPlayerState->SetPlayerID(PlayerID);

	FString LogInString=FString::Printf(TEXT("%d has joined the game / but didnt generated ID yet."),PlayerID);
	//-> this is for when player made stringID

	MultiChatSub->HandleChatMessage(PlayerController,TEXT("Server"), LogInString);
}

void AMulti_GameModeBase::Logout(AController* Exiting)
{
	// LogOut Signal
	AMulti_PlayerController* PlayerController;
	AMulti_PlayerState* MultPlayerState;
	UMultiChatSubsystem* MultiChatSub;
	
	if (!GetInfoForLogState(Exiting,PlayerController, MultPlayerState, MultiChatSub ))
	{
		//error, requirements failed
		return;
	}
	
	EveryPlayerController.Remove(PlayerController);

	FString PlayerID=FString::FromInt(MultPlayerState->GetPlayerID());
	FString PlayerStringID=MultPlayerState->GetPlayerIDString();
	
	// log out before setting stringID-> just id, else-> playerStringID
	FString LogOutString=FString::Printf(TEXT("%s has left the game"),
		*(MultPlayerState->DidIDStringSettled()? PlayerStringID:PlayerID));

	MultiChatSub->HandleChatMessage(PlayerController, TEXT("Server"), LogOutString);
	
	Super::Logout(Exiting);
}

bool AMulti_GameModeBase::GetInfoForLogState(AController* PlayerController, AMulti_PlayerController*& MultController,
	AMulti_PlayerState*& MultPlayerState,UMultiChatSubsystem*& MultiChatSub) const
{
	MultController=Cast<AMulti_PlayerController>(PlayerController);
	if (!IsValid(MultController))
	{
		UE_LOG(GameMode_Log, Error,
			TEXT("AMulti_GameModeBase::GetInfoForLogState >> Failed to get PlayerController"));
		return false;
	}
	MultPlayerState=MultController->GetPlayerState<AMulti_PlayerState>();
	if (!IsValid(MultPlayerState))
	{
		UE_LOG(GameMode_Log, Error,
			TEXT("AMulti_GameModeBase::GetInfoForLogState >> Failed to get PlayerState"));
		return false;
	}
	MultiChatSub=GetGameInstance()->GetSubsystem<UMultiChatSubsystem>();
	if (!IsValid(MultiChatSub))
	{
		UE_LOG(GameMode_Log, Error,
		TEXT("AMulti_GameModeBase::GetInfoForLogState >> Failed to get MultiChatSubsystem"));
		return false;
	}
	
	return true;
}

#pragma endregion

//======== Game Rule and Logics ======================================================================================//
#pragma region Game Rule & Logics
//helper
ETarotCardType GetTarotCardTypeByInt(uint8 CardIntValue)
{
	if (CardIntValue==0)
	{
		return ETarotCardType::Potential;
	}
	if (CardIntValue>=1 && CardIntValue<=7)
	{
		return ETarotCardType::Mind;
	}
	if (CardIntValue>=8 && CardIntValue<=14)
	{
		return ETarotCardType::Body;
	}
	if (CardIntValue>=15 && CardIntValue<=21)
	{
		return ETarotCardType::Spirit;
	}

	return ETarotCardType::None;
}



void AMulti_GameModeBase::PopulateEveryCardList()
{
	CardList.Empty();//reset just in case

	int32 CardCount=static_cast<int32>(ETarotCard::CardListEnd);
	
	for (int32 i=0;i<CardCount;i++)
	{
		CardList.Add(static_cast<ETarotCard>(i));
	}
}

void AMulti_GameModeBase::PopulateCardListWithFilters(TSet<ETarotCardType> TypeList)
{
	CardList.Empty();//reset just in case

	int32 CardCount=static_cast<int32>(ETarotCard::CardListEnd);
	for (int32 i=0;i<CardCount;i++)
	{
		ETarotCardType Type=GetTarotCardTypeByInt(i);
		if (!TypeList.Contains(Type))
		{
			// no matching filter type
			continue;
		}
		CardList.Add(static_cast<ETarotCard>(i));
	}
}

TArray<ETarotCard> AMulti_GameModeBase::GenerateRandomAnswer()
{
	//valid Check
	if (AnswerCardCount>CardList.Num())
	{
		UE_LOG(GameMode_Log, Error,
			TEXT("AMulti_GameModeBase::GenerateRandomAnswer >> Not enough card to put, "
		"Requesting CardCound:%d / PopulatedCardCount:%d "), AnswerCardCount,CardList.Num());
		
		return GeneratedAnswer;
	}
	
	FMath::RandInit(FDateTime::Now().GetTicks());
	while (GeneratedAnswer.Num()<AnswerCardCount)
	{
		int32 Index=FMath::RandRange(0,CardList.Num()-1);
		
		if (GeneratedAnswer.Contains(CardList[Index]))//prevent dup
		{
			continue;
		}
		
		GeneratedAnswer.Add(CardList[Index]);
	}

	
	return GeneratedAnswer;
}

void AMulti_GameModeBase::JudgeGivenAnswer(const FAnswerStruct& InAnswer)
{
	if (InAnswer.StrikeCount<=0 && InAnswer.BallCount<=0)// no matching result
	{
		// out
		return;
	}
	if (InAnswer.StrikeCount==AnswerCardCount)// guessed all card correctly
	{
		// HomeRun
		return;
	}
	//

	//inform the count value of the given answer's result
	
	
}

void AMulti_GameModeBase::IncrementGuessCount(APlayerController* InPC)
{
	AMulti_PlayerState* MultPlayerState=InPC->GetPlayerState<AMulti_PlayerState>();
	if (!IsValid(MultPlayerState))
	{
		//error, cannot get valid ps
		return;
	}
	
	MultPlayerState->IncrementOrDecrementGuessCount(true);
}

#pragma endregion
