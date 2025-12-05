// Copyright Epic Games, Inc. All Rights Reserved.

#include "NumbBall.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, NumbBall, "NumbBall" );

// MultiChat
#pragma region MultiChat
/*void MultiChatFunctionLibrary::DebugPrintString(const AActor* InWorldContextActor, const FString& InString, FColor Color,
	float DisplayTime)
{
	if (!IsValid(GEngine)||!IsValid(InWorldContextActor))
		return;

	// if the actor is client or listen server(guest)
	if (InWorldContextActor->GetNetMode()==NM_Client||InWorldContextActor->GetNetMode()==NM_ListenServer)
	{
		GEngine->AddOnScreenDebugMessage(-1, DisplayTime, Color, InString);
		// print it on the screen
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("%s"), *InString);
		// log it
	}
		
}

FString MultiChatFunctionLibrary::GetNetModeString(const AActor* InWorldContextActor)
{
	if (!IsValid(InWorldContextActor))
		return TEXT("None");

	ENetMode NetMode = InWorldContextActor->GetNetMode();
	
	switch (NetMode)
	{
		// StandAlone
		case NM_Standalone:
		return TEXT("Standalone");
		
		// Client
		case NM_Client:
		return TEXT("Client");
		
		// Server
		case NM_ListenServer:
		return TEXT("ListenServer");
		
		case NM_DedicatedServer:
		return TEXT("DedicatedServer");

		//Error
		default:
		return TEXT("None");
	}
}



void MultiChatFunctionLibrary::DebugPrintStringByNetMode(const AActor* InWorldContextActor, const FString& InString,
	float DisplayTime)
{
	ENetMode NetMode = InWorldContextActor->GetNetMode();
	
	FString NetModeString;
	FColor StringColor;
	
	switch (NetMode)
	{
		// StandAlone
		case NM_Standalone:
		NetModeString = TEXT("Standalone");
		StringColor=FColor::White;
		break;
		
		// Client
		case NM_Client:
		NetModeString = TEXT("Client");
		StringColor=FColor::Cyan;
		break;
		
		// Server
		case NM_ListenServer:
		NetModeString = TEXT("ListenServer");
		StringColor=FColor::Green;
		break;
		
		case NM_DedicatedServer:
		NetModeString = TEXT("DedicatedServer");
		StringColor=FColor::Green;
		break;
		
		//Error
		default:
		NetModeString = TEXT("None");
		StringColor=FColor::Red;
		break;
	}
	
	FString CombinedString= FString::Printf(TEXT("%s: %s"), *NetModeString, *InString);
	DebugPrintString(InWorldContextActor, CombinedString, StringColor, DisplayTime);
}
/*
FString MultiChatFunctionLibrary::GetNetModeString(const AActor* InWorldContextActor)
{
	if (!IsValid(InWorldContextActor))
		return TEXT("None");

	ENetMode NetMode = InWorldContextActor->GetNetMode();
	return FString::Printf(TEXT("%s"),*UEnum::GetValueAsString(NetMode));
	
	/*switch (NetMode)
	{
		// StandAlone
	case NM_Standalone:
		
		
		// Client
		case NM_Client:
		return TEXT("Client");
		
		// Server
		case NM_ListenServer:
		case NM_DedicatedServer:
		return TEXT("Server");

		//Error
		default:
		return TEXT("None");
	}#3##2#
}
#1#

FString MultiChatFunctionLibrary::GetRoleString(const AActor* InActor)
{
	if (!IsValid(InActor))
	{
		return TEXT("None");
	}

	FString LocalRoleString=UEnum::GetValueAsString(TEXT("Engine.ENetRole"),InActor->GetLocalRole());
	FString RemoteRoleString=UEnum::GetValueAsString(TEXT("Engine.ENetRole"),InActor->GetRemoteRole());

	return FString::Printf(TEXT("%s/%s"), *LocalRoleString, *RemoteRoleString);
}*/

#pragma endregion