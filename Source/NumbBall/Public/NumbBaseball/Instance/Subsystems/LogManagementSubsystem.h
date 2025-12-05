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

	FString PlayerID;
	FString PlayerAccount;
	FString PlayerPassword;
	
};

UCLASS()
class NUMBBALL_API ULogManagementSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()


	//TMap<TObjectPtr<APlayerController>, FClientInfo> ClientInfoStorage;
	TMap<int32, FClientInfo> ClientInfoStorage;

	void RegisterNewClient(FClientInfo NewClientInfo);
	
	void TrySettingAccount(const FString& NewAccount);
	void TrySettingPassword(const FString& NewPassword);
};
