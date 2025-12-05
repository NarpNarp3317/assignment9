// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/Player/Controller/Multi_PlayerController.h"

#include "NumbBaseball/ManagerComps/PC_MultiChatComponent.h"

DEFINE_LOG_CATEGORY(MultiPlayerController);

AMulti_PlayerController::AMulti_PlayerController()
{
	MultiChatComponent = CreateDefaultSubobject<UPC_MultiChatComponent>(TEXT("MultiChatComponent"));
}

void AMulti_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!MultiChatComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("AMulti_PlayerController::BeginPlay >> MultiChatComponent is NULL"));
	}

	//Activate Managers
	ActivateManagerComponents();
	
}

void AMulti_PlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	//Deactivate Managers
	DeactivateManagerComponents();
	
	Super::EndPlay(EndPlayReason);
}

void AMulti_PlayerController::ActivateManagerComponents()
{
	// MultiChat
	if (MultiChatComponent)
	{
		IComponentActivationInterface::Execute_ActivateComponent(MultiChatComponent);
	}
}

void AMulti_PlayerController::DeactivateManagerComponents()
{
	//MultiChat
	if (MultiChatComponent)
	{
		IComponentActivationInterface::Execute_DeactivateComponent(MultiChatComponent);
	}
}


