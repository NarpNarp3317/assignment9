// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CoreGameMode.generated.h"

class UMultiChatSubsystem; 
class APlayerController;

UCLASS()
class NUMBBALL_API ACoreGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACoreGameMode();
	
protected:
	// Cached pointer to the Game Instance Subsystem for easy access
	// This is the non-replicated core of your chat system.
	UPROPERTY(VisibleInstanceOnly, Category = "Chat System")
	TObjectPtr<UMultiChatSubsystem> ChatSubsystem;
	
protected:
	// Called when the game starts or when a level is loaded
	virtual void BeginPlay() override;

	// --- Subsystem Management ---

	// Helper function Get the Subsystem
	UMultiChatSubsystem* GetChatSubsystem() const;
    
	// Virtual function to handle a successful player login/spawn
	virtual void PostLogin(APlayerController* NewPlayer) override;

	// Virtual function to handle a player leaving the server
	virtual void Logout(AController* Exiting) override;
	
	// Server-side function that the PlayerController Component calls 
	// to submit a message to the Subsystem.
	virtual void HandleChatMessageFromPlayer(
		APlayerController* Sender,
		const FString& MessageText,
		const FName& ChatRoomID);
};