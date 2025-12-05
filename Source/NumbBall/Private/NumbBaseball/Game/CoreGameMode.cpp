// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/CoreGameMode.h"

ACoreGameMode::ACoreGameMode()
{
}

void ACoreGameMode::BeginPlay()
{
	Super::BeginPlay();
}

UMultiChatSubsystem* ACoreGameMode::GetChatSubsystem() const
{
}

void ACoreGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
}

void ACoreGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
}

void ACoreGameMode::HandleChatMessageFromPlayer(APlayerController* Sender, const FString& MessageText,
	const FName& ChatRoomID)
{
}
