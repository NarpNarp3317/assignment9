// Fill out your copyright notice in the Description page of Project Settings.


#include "Instance/Subsystems/MultiChatSubsystem.h"

#include "Player/Controller/Multi_PlayerController.h"
#include "ManagerComps/PC_MultiChatComponent.h"


//Log
DEFINE_LOG_CATEGORY(MultiChatSubsystem);

void UMultiChatSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	ChatHistory.Empty();
	CurrentChatIndex=0;
}

void UMultiChatSubsystem::Deinitialize()
{
	ChatHistory.Empty();
	
	Super::Deinitialize();
}

void UMultiChatSubsystem::HandleChatMessage(const AActor* ContextActor, const FString& SenderID, const FString& Message)
{
	if (!IsActorFromServer(ContextActor)) return;

	AddChatMessage(SenderID, Message);

	if (HandleIfMessageIsCheatCode(Message))// it was cheat code, and it is handled
	{
		
	}
	else // not a cheat code.
	{
		
	}

	
}

void UMultiChatSubsystem::AddChatMessage(const FString& SenderID, const FString& Message)
{
	FChatMessageInfo ChatMessageInfo(SenderID, Message);
	ChatMessageInfo.SetChatIndex(CurrentChatIndex++);// chat id

	ChatHistory.Add(ChatMessageInfo);//add to the storage
	
	RemoveOldMessageIfNeeded();//trim the storage
	
	UE_LOG(LogTemp, Log, TEXT("UMultiChatSubsystem::AddChatMessage >> [%s] %s at %s"),
	 *ChatMessageInfo.SenderID, *ChatMessageInfo.Message, *ChatMessageInfo.TimeStamp.ToString());

	//notify(server)
	OnChatMessageUpdated.Broadcast(ChatMessageInfo);

	//notify(clients)
	NotifyEveryClients();
}

bool UMultiChatSubsystem::IsActorFromServer(const AActor* ContextActor) const
{
	if (!IsValid(ContextActor))
	{
		UE_LOG(MultiChatSubsystem, Error, TEXT("UMultiChatSubsystem::IsActorFromServer >> Invalid ContextActor"));
		return false;
	}
	if (!ContextActor->HasAuthority())// check the server
	{
		// it is client, ignore it. only for the server
		UE_LOG(MultiChatSubsystem, Warning,
			TEXT("UMultiChatSubsystem::IsActorFromServer >> %s has no authority. it is client."),
			*ContextActor->GetName());
		return false;
	}

	UE_LOG(MultiChatSubsystem, Log,
			TEXT("UMultiChatSubsystem::IsActorFromServer >> %s has authority. it is server."),
			*ContextActor->GetName());
	return true;
}

void UMultiChatSubsystem::RemoveOldMessageIfNeeded()//trim the oldest
{
	while (ChatHistory.Num() > MaxChatLimit)
	{
		ChatHistory.RemoveAt(0);
	}
}


void UMultiChatSubsystem::NotifyEveryClients()
{
	if (!GetWorld())
	{
		UE_LOG(MultiChatSubsystem, Error, TEXT("UMultiChatSubsystem::NotifyEveryClients >> Invalid UWorld"));
		return;
	}

	//for (TActorIterator<AMulti_PlayerController> It(GetWorld()); It;++It)
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AMulti_PlayerController* PC=Cast<AMulti_PlayerController>(*It);
		if (!IsValid(PC))
		{
			UE_LOG(MultiChatSubsystem, Error,
				TEXT("UMultiChatSubsystem::NotifyEveryClients >> Invalid PlayerController"));
			continue;
		}
		
		UPC_MultiChatComponent* MultiChatComp= PC->GetMultiChatComponent();
		if(!IsValid(MultiChatComp))
		{
			UE_LOG(MultiChatSubsystem, Error,
        				TEXT("UMultiChatSubsystem::NotifyEveryClients >> Invalid MultiChatComp"));
        			continue;
		}
		
		MultiChatComp->ClientRPC_RefreshChat();
	}
}

bool UMultiChatSubsystem::CensorIfNeeded(const FString& Message)
{
	return false;// temp
	//TODO: Do Censorship here
}

bool UMultiChatSubsystem::HandleIfMessageIsCheatCode(const FString& Message)
{
	if (false /*if it is not cheat code*/)
	{
		// not a cheat code, just pass
		return false;
	}

	//if it is cheat code
	//TODO: Handle Cheat code here 


	return true;
}
