// Fill out your copyright notice in the Description page of Project Settings.


#include "Instance/Subsystems/LogManagementSubsystem.h"

DEFINE_LOG_CATEGORY(LoginSubsystem);

bool ULogManagementSubsystem::RegisterNewClient(int32 PlayerID, const FString& Account, const FString& Password)
{
	if (DoesAccountExist(Account))
		return false;
	
	FClientInfo Info;
	Info.PlayerAccount = Account;
	Info.PlayerPassword = Password;

	ClientInfoStorage.Add(PlayerID, Info);
	return true;
}

bool ULogManagementSubsystem::DoesAccountExist(const FString& Account) const
{
	for (const auto& Pair : ClientInfoStorage)
	{
		if (Pair.Value.PlayerAccount == Account)
		{
			UE_LOG(LoginSubsystem, Log,
				TEXT("ULogManagementSubsystem::DoesAccountExist >> Account[%s] found."),
				*Account);
			return true;
		}
	}
	
	UE_LOG(LoginSubsystem, Error,
		TEXT("ULogManagementSubsystem::DoesAccountExist >> Account[%s] Not found."),
		*Account);
	return false;
}

bool ULogManagementSubsystem::IsLoginInfoValid(const FString& Account, const FString& Password) const
{
	for (const auto& Pair : ClientInfoStorage)
	{
		const FClientInfo& Info = Pair.Value;

		if (Info.PlayerAccount == Account && Info.PlayerPassword == Password)
		{
			UE_LOG(LoginSubsystem, Log,
				TEXT("ULogManagementSubsystem::DoesAccountExist >> AccountInfo Matched. ID[%s] PW[%s]"),
				*Account, *Password);
			return true;
		}
	}

	UE_LOG(LoginSubsystem, Error,
		TEXT("ULogManagementSubsystem::DoesAccountExist >> No AccountInfo Matched. ID[%s] PW[%s]"),
		*Account, *Password);

	return false;
}

bool ULogManagementSubsystem::GetClientInfo(int32 PlayerID, FClientInfo& OutInfo) const
{
	if (const FClientInfo* Found = ClientInfoStorage.Find(PlayerID))
	{
		OutInfo = *Found;
		return true;
	}

	UE_LOG(LoginSubsystem, Error,
	TEXT("ULogManagementSubsystem::DoesAccountExist >> no client info found"));
	return false;
}
