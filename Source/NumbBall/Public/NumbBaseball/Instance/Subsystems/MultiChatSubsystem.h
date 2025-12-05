// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MultiChatSubsystem.generated.h"


/*
 *	so this is the place holder management place where the updated chat is taken cared of
 *
 *	most of the job will be done in the server, cause this is the certificated system( server managing chat)
 *
 *	this will be the place of only truth and clients will follow it.
 * 
 */


//Log
DECLARE_LOG_CATEGORY_EXTERN(MultiChatSubsystem, Log, All);


//Requirements
USTRUCT(BlueprintType)
struct FChatMessageInfo
{
	GENERATED_BODY()

	//default 
	FChatMessageInfo():SenderID(TEXT("XXXXX")), Message(TEXT("XXXXX")),ChatIndex(-1)
	{
		TimeStamp=FDateTime::Now();
	}
	// with param
	FChatMessageInfo(const FString& NewSenderID, const FString& NewMessage):
	SenderID(NewSenderID), Message(NewMessage),ChatIndex(-1)
	{
		TimeStamp=FDateTime::Now();
	}
	
	
	UPROPERTY(BlueprintReadOnly)
	FString SenderID;

	UPROPERTY(BlueprintReadOnly)
	FString Message;

	UPROPERTY(BlueprintReadOnly)
	FDateTime TimeStamp;// to record the time of uploading chat

private:
	int32 ChatIndex=0;// ID for the message
public:
	void SetChatIndex(int32 InChatIndex){ChatIndex=InChatIndex;}
	int32 GetChatIndex()const {return ChatIndex;}
};

//Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChatMessageUpdated, const FChatMessageInfo&, NewMessageInfo);


UCLASS()
class NUMBBALL_API UMultiChatSubsystem :
	public UGameInstanceSubsystem
{
	GENERATED_BODY()

protected:
	TArray<FChatMessageInfo> ChatHistory;

	int32 MaxChatLimit=100;

private:
	int32 CurrentChatIndex=0;
	
public:
	UPROPERTY(BlueprintAssignable)//delegate
	FOnChatMessageUpdated OnChatMessageUpdated;
	
public:
	//.... didnt know there was initialization function .... fuck
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	void HandleChatMessage(const AActor* ContextActor, const FString& SenderID, const FString& Message);
	
	void AddChatMessage(const FString& SenderID, const FString& Message);
	const TArray<FChatMessageInfo>& GetChatHistory() const{return ChatHistory;}

	bool IsActorFromServer(const AActor* ContextActor) const;
	
private:
	//helper
	void RemoveOldMessageIfNeeded();// remove the oldest message when storage reaches limit

	// notify every player controller(clients)
	void NotifyEveryClients();

	bool CensorIfNeeded(const FString& Message);
	
	bool HandleIfMessageIsCheatCode(const FString& Message);
		
};
