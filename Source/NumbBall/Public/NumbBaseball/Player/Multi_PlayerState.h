// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Multi_PlayerState.generated.h"

/**
 * 
 */

DECLARE_LOG_CATEGORY_EXTERN(PlayerState_Log, Log, All);

UCLASS()
class NUMBBALL_API AMulti_PlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	AMulti_PlayerState();


	
	// add replicated variables in here
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
protected:
	
	//ID
	UPROPERTY(Replicated)
	FString PlayerStringID;// this is for string id (ex. NarpNarp3317)// after log in, set id by choice
	UPROPERTY(Replicated)
	uint8 PlayerNumID=0;// this is the id for verification -> the order of the entrance (like ticket for waiting line)
	UPROPERTY(Replicated)
	bool bDidStringIDSettled=false;

	//GamePlay GuessCount
	
	UPROPERTY(Replicated)
	int32 CurrentGuessCount=0;
	
	//UPROPERTY(Replicated)
	int32 MaxGuessCount;// this might not be needed in here*/

public:
	// Setter Getter
	void SetPlayerID(uint8 InPlayerID){PlayerNumID=InPlayerID;}
	uint8 GetPlayerID()const {return PlayerNumID;}
	
	bool SetPlayerIDString(const FString& InPlayerIDString);
	FString GetPlayerIDString() const {return PlayerStringID;}

	bool DidIDStringSettled() const {return bDidStringIDSettled;}

	//Guess count
	void IncrementOrDecrementGuessCount(bool bIsIncrement);
	void SetCurrentGuessCount(int32 InCurrentGuessCount);
	
};
