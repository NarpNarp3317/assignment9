// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/ManagerComps/PC_MultiChatComponent.h"

#include "Instance/Subsystems/MultiChatSubsystem.h"
#include "NumbBaseball/UI/MultiChatInput.h"
#include "NumbBaseball/Player/Controller/Multi_PlayerController.h"
#include "Player/Multi_PlayerState.h"


//Define
DEFINE_LOG_CATEGORY(MultiChatComponent);


UPC_MultiChatComponent::UPC_MultiChatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);// enable this comp to be replicated
}


// Called when the game starts
void UPC_MultiChatComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(MultiChatComponent, Warning, TEXT(" UPC_MultiChatComponent::BeginPlay"));// for checking
}

void UPC_MultiChatComponent::ActivateComponent_Implementation()
{
	//setup
	SettleOwnerController();//owner
	SetupChatInputWidget();//widget
	
	if (!IsValidLocalController()) return;
	
	// for the client's activation list
	// input mode
	FInputModeUIOnly UIOnlyInputMode;
	OwnerController->SetInputMode(UIOnlyInputMode);
	
	UE_LOG(MultiChatComponent, Log,
		TEXT("UMultiChatComponent::ActivateManagerComponent >> InputMode -> UIOnlyInputMode"));
	
	// UI
	if (IsValid(ChatInputWidget_Instance))
	{
		ChatInputWidget_Instance->AddToViewport();
	}
	// caching subsystem and binding done in here
	SetupSubsystem();
}

void UPC_MultiChatComponent::DeactivateComponent_Implementation()
{
	if (!IsValidLocalController())return;
	
	// input mode
	FInputModeGameAndUI GameUIInputMode;//default input mode
	OwnerController->SetInputMode(GameUIInputMode);

	UE_LOG(MultiChatComponent, Log,
		TEXT("UMultiChatComponent::DeactivateManagerComponent >> InputMode -> GameUIInputMode"));
	
	// UI
	if (IsValid(ChatInputWidget_Instance))
	{
		ChatInputWidget_Instance->RemoveFromParent();
		
		UE_LOG(MultiChatComponent, Log,
			TEXT("UMultiChatComponent::DeactivateManagerComponent >> Widget Removed"));
	}

	// subsystem
	UnbindFromSubsystem();
}

void UPC_MultiChatComponent::SetAndSendMessage(const FString& InMessage)
{
	if (!IsValidLocalController())return;
	
	CacheMessageString(InMessage);// for ui
	
	Server_SendChat(InMessage);//sent do server
}

void UPC_MultiChatComponent::CacheMessageString(const FString& InMessage)// this is bined with the ui commited event
{
	ChatMessageString = InMessage;
	
	UE_LOG(MultiChatComponent, Log,
			TEXT("UMultiChatComponent::DeactivateManagerComponent >> Message cached: %s"),
			*ChatMessageString);
}

void UPC_MultiChatComponent::PrintMessageString(const FString& InMessage)
{
	//temp
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, InMessage);
	}
}

void UPC_MultiChatComponent::Server_SendChat_Implementation(const FString& InMessage)
{
	if (!IsValid(OwnerController))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::ServerRPCPrintChatMessageString_Implementation >> Invalid OwnerController"));
		return;
	}

	UMultiChatSubsystem* ChatSubsystem=OwnerController->GetGameInstance()->GetSubsystem<UMultiChatSubsystem>();
	if (!IsValid(ChatSubsystem))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::ServerRPCPrintChatMessageString_Implementation >> Invalid ChatSubsystem"));
		return;
	}

	FChatMessageInfo ChatMessage = ComposeChatMessageInfoFromLocalPlayer(InMessage);
	ChatSubsystem->HandleChatMessage(OwnerController, ChatMessage.SenderID, ChatMessage.Message);
}


FChatMessageInfo UPC_MultiChatComponent::ComposeChatMessageInfoFromLocalPlayer(const FString& MessageString) const
{
	if (!OwnerController) 
	{
		UE_LOG(MultiChatComponent, Warning,
			TEXT(" UPC_MultiChatComponent::ComposeChatMessageInfoFromLocalPlayer >> Invalid OwnerController"));
		
		return FChatMessageInfo();
	}
	
	APlayerState* UncastedPlayerState=OwnerController->PlayerState;
	if (!UncastedPlayerState)
	{
		UE_LOG(MultiChatComponent, Warning,
			TEXT(" UPC_MultiChatComponent::ComposeChatMessageInfoFromLocalPlayer >> Invalid PlayerState"));
		
		return FChatMessageInfo();
	}

	FChatMessageInfo NewMessageInfo;
	NewMessageInfo.SetChatIndex(-1);
	NewMessageInfo.Message=MessageString;
	NewMessageInfo.TimeStamp=FDateTime::Now();

	AMulti_PlayerState* PlayerState=Cast<AMulti_PlayerState>(UncastedPlayerState);
	if (!PlayerState)// invlaid multiplayerstate
	{
		NewMessageInfo.SenderID = OwnerController->PlayerState->GetPlayerName();// use default player name
	}
	else //valid multi_playerstate
	{
		NewMessageInfo.SenderID = PlayerState->GetPlayerIDString();
	}

	//Compose done
	return NewMessageInfo;
}


void UPC_MultiChatComponent::ClientRPC_RefreshChat_Implementation()
{
	if (!MultiChatSubsystem)
	{
		UE_LOG(MultiChatComponent, Error,
		TEXT("UMultiChatComponent::ClientRPC_RefreshChat_Implementation >> Invalid MultiChatSubsystem"));
		return;
	}

	const TArray<FChatMessageInfo> Messages= MultiChatSubsystem->GetChatHistory();
	// if no chat was stored
	if (Messages.Num() <= 0)
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::OnChatMessageUpdated >> No stored chats in ChatSubsystem"));
		return;
	}
	
	for (const FChatMessageInfo& Message:Messages)// find chat matches with chat id
	{
		if (Message.GetChatIndex()>LastPrintedChatIndex)
		{
			FString UpdateString=FString::Printf(TEXT("[%s]: %s"), *Message.SenderID, *Message.Message);
			PrintMessageString(UpdateString);
			LastPrintedChatIndex = Message.GetChatIndex();

			UE_LOG(MultiChatComponent, Log,
				TEXT("UMultiChatComponent::OnChatMessageUpdated >> %s"),*UpdateString);
		}
	}

	UE_LOG(MultiChatComponent, Log,
		TEXT("UMultiChatComponent::OnChatMessageUpdated >> LogUpdate Finished for the client"));
}

void UPC_MultiChatComponent::SetCanSendChatMessage(bool InCanSendChatMessage)
{
	// there could be more conditions but for now, just setter
	bCanSendChatMessage = InCanSendChatMessage;
}

void UPC_MultiChatComponent::HandleLocalSubsystemChatUpdated(const FChatMessageInfo& NewMessageInfo)
{
	ClientRPC_RefreshChat();
}

void UPC_MultiChatComponent::SetupSubsystem()
{
	if (!IsValid(OwnerController))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::BindToSubsystem >> OwnerController, cannot bind"));
		return;
	}
	//Get MultiChatSubsystem
	UMultiChatSubsystem* MultiChatSub = OwnerController->GetGameInstance()->GetSubsystem<UMultiChatSubsystem>();
	
	if (!IsValid(MultiChatSub))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::BindToSubsystem >> Invalid MultiChatSubsystem, cannot bind"));
		return;
	}
	
	MultiChatSubsystem = MultiChatSub;//cache it
	
	UE_LOG(MultiChatComponent, Log,
			TEXT("UMultiChatComponent::BindToSubsystem >> MultiChatSubsystem cached"));
	
	MultiChatSubsystem->OnChatMessageUpdated.AddDynamic(this, &UPC_MultiChatComponent::HandleLocalSubsystemChatUpdated);
}

void UPC_MultiChatComponent::UnbindFromSubsystem()
{
	if (!IsValid(MultiChatSubsystem))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::UnbindFromSubsystem >> Invalid MultiChatSubsystem, cannot unbind"));
		return;
	}

	MultiChatSubsystem->OnChatMessageUpdated.RemoveDynamic(this, &UPC_MultiChatComponent::HandleLocalSubsystemChatUpdated);
	MultiChatSubsystem=nullptr;
}

void UPC_MultiChatComponent::SettleOwnerController()
{
	AMulti_PlayerController* PlayerController = Cast<AMulti_PlayerController>(GetOwner());
	if (!IsValid(PlayerController))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::GetOwnerPlayerController >> Invalid Owner Controller"));
		return;
	}

	OwnerController=PlayerController;
	UE_LOG(MultiChatComponent, Log,
				TEXT("UMultiChatComponent::GetOwnerPlayerController >> OwnerSettled"));
}

void UPC_MultiChatComponent::SetupChatInputWidget()
{
	if (!OwnerController->IsLocalController())// if the owner is not client
	{
		return;// no need to set up the widget
	}
	
	if (!IsValid(ChatInputWidget_Class))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::SetupChatInputWidget >> Invalid Widget Class"));
		return;
	}
	UMultiChatInput* Widget=CreateWidget<UMultiChatInput>(OwnerController, ChatInputWidget_Class);
	if (!IsValid(Widget))
	{
		UE_LOG(MultiChatComponent, Error,
			TEXT("UMultiChatComponent::SetupChatInputWidget >> Creating %s failed"),
			*ChatInputWidget_Class->GetName());
		return;
	}

	ChatInputWidget_Instance=Widget;
	//ChatInputWidget_Instance->AddToViewport();-> for activation
	UE_LOG(MultiChatComponent, Log,
			TEXT("UMultiChatComponent::SetupChatInputWidget >> %s Created"),
			*ChatInputWidget_Class->GetName());
}

bool UPC_MultiChatComponent::IsValidLocalController() const
{
	return IsValid(OwnerController) && OwnerController->IsLocalController();
}
