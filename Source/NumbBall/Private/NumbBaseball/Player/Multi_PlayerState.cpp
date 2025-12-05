// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/Player/Multi_PlayerState.h"

#include "Net/UnrealNetwork.h"

//Log
DEFINE_LOG_CATEGORY(PlayerState_Log)


AMulti_PlayerState::AMulti_PlayerState()
{
	bReplicates=true;
}

void AMulti_PlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	// Replicated Variables here
	//ID
	DOREPLIFETIME(ThisClass, PlayerStringID);
	DOREPLIFETIME(ThisClass, PlayerNumID);
	DOREPLIFETIME(ThisClass, bDidStringIDSettled);
	//GuessCount
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
	//DOREPLIFETIME(ThisClass, MaxGuessCount);// not so sure
}

bool AMulti_PlayerState::SetPlayerIDString(const FString& InPlayerIDString)
{
	// checking here

	// if there is reason for preventing inplayerIDstring
	// request retry


	
	PlayerStringID = InPlayerIDString;
	UE_LOG(PlayerState_Log, Log,
		TEXT("AMulti_PlayerState::SetPlayerIDString >> Player %d's ID:%s"), PlayerNumID, *PlayerStringID)
	return true;
}

void AMulti_PlayerState::IncrementOrDecrementGuessCount(bool bIsIncrement)
{
	if (bIsIncrement)
	{
		++CurrentGuessCount;
	}
	else
	{
		--CurrentGuessCount;
	}
	SetCurrentGuessCount(CurrentGuessCount);
}

void AMulti_PlayerState::SetCurrentGuessCount(int32 InCurrentGuessCount)
{
	
	CurrentGuessCount=FMath::Clamp(InCurrentGuessCount, 0, MaxGuessCount);//clamp

	if (InCurrentGuessCount<0||InCurrentGuessCount>MaxGuessCount)// out of range clamp condition
	{
		UE_LOG(PlayerState_Log, Log,
			TEXT("AMulti_PlayerState::SetCurrentGuessCount >> Value %d clamped to %d"),
			InCurrentGuessCount, CurrentGuessCount)	
	}
}
