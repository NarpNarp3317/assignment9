// Fill out your copyright notice in the Description page of Project Settings.


#include "Instance/Subsystems/LogManagementSubsystem.h"

bool ULogManagementSubsystem::RegisterNewClient(int32 PlayerID, const FString& Account, const FString& Password)
{
	if (DoesAccountExist(Account))
	{
		return false;
	}

	FClientInfo Info;
	Info.PlayerAccount = Account;
	Info.PlayerPassword = Password; // Consider hashing later

	ClientInfoStorage.Add(PlayerID, Info);
	return true;
}

bool ULogManagementSubsystem::DoesAccountExist(const FString& Account) const
{
	for (const auto& Pair : ClientInfoStorage)
	{
		if (Pair.Value.PlayerAccount == Account)
		{
			return true;
		}
	}
	return false;
}

bool ULogManagementSubsystem::ValidateLogin(const FString& Account, const FString& Password) const
{
	for (const auto& Pair : ClientInfoStorage)
	{
		const FClientInfo& Info = Pair.Value;

		if (Info.PlayerAccount == Account &&
			Info.PlayerPassword == Password)
		{
			return true;
		}
	}

	return false;
}

bool ULogManagementSubsystem::GetClientInfo(int32 PlayerID, FClientInfo& OutInfo) const
{
	if (const FClientInfo* Found = ClientInfoStorage.Find(PlayerID))
	{
		OutInfo = *Found;
		return true;
	}
	return false;
}
