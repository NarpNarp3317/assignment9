// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LogManagementSubsystem.generated.h"

/**
 *  this is for management of the client's log state
 *
 *		it will store the new client's account and store it.
 *		it will compare existing account and prevent duplicated account
 */


USTRUCT()
struct FClientInfo
{
	GENERATED_BODY()
	
	FString PlayerAccount;
	FString PlayerPassword;
};

//Log
DECLARE_LOG_CATEGORY_EXTERN(LoginSubsystem, All, All);

UCLASS()
class NUMBBALL_API ULogManagementSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
protected:
	//TMap<TObjectPtr<APlayerController>, FClientInfo> ClientInfoStorage;
	//--> the pointer will be regenerated in the new level. so this wont do its job
	
	TMap<int32, FClientInfo> ClientInfoStorage;
	//--> use id for the checkintg
	//also, only stored on server, remains alive through all levels
	
public:
	// Register a new account. Returns true if success, false if account exists
	bool RegisterNewClient(int32 PlayerID, const FString& Account, const FString& Password);
	// Check if account name already exists
	bool DoesAccountExist(const FString& Account) const;
	// Validate login attempt 
	bool IsLoginInfoValid(const FString& Account, const FString& Password) const;
	// Get stored client info (if needed for gameplay)
	bool GetClientInfo(int32 PlayerID, FClientInfo& OutInfo) const;
};
