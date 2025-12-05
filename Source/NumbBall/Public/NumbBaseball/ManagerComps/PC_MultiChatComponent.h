// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NumbBaseball/ManagerComps/ComponentActivationInterface.h"
#include "PC_MultiChatComponent.generated.h"


//forward
struct FChatMessageInfo;
class AMulti_PlayerController;
class UMultiChatInput;
class UMultiChatSubsystem;

DECLARE_LOG_CATEGORY_EXTERN(MultiChatComponent, Log, All);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class NUMBBALL_API UPC_MultiChatComponent
	:
	public UActorComponent,
	public IComponentActivationInterface
	
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UPC_MultiChatComponent();
	
protected:
	UPROPERTY()
	AMulti_PlayerController* OwnerController=nullptr;

	// Chat Widget
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMultiChatInput> ChatInputWidget_Class;
	UPROPERTY()
	TObjectPtr<UMultiChatInput> ChatInputWidget_Instance;

	//Chat Subsystem
	UPROPERTY()
	UMultiChatSubsystem* MultiChatSubsystem=nullptr;

private:
	FString ChatMessageString;// cache typed string

	int32 LastPrintedChatIndex=-1;//-1== no chat printed yet--> for finding matching chat from subsystem

	bool bCanSendChatMessage=true;

	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
public:

	// Activation Interface
	virtual void ActivateComponent_Implementation() override;
	virtual void DeactivateComponent_Implementation() override;
	
	void SetAndSendMessage(const FString& InMessage);
	
	UFUNCTION(Server, Reliable)
	void Server_SendChat(const FString& InMessage);
	
	UFUNCTION(Client, Reliable)
	void ClientRPC_RefreshChat();

	// make chat message
	FChatMessageInfo ComposeChatMessageInfoFromLocalPlayer(const FString& MessageString) const;
	

	// chat enable disable
	bool CanSendChatMessage() const{return bCanSendChatMessage;}
	
	void SetCanSendChatMessage(bool InCanSendChatMessage);
	
private:
	// Setups
	void SettleOwnerController();
	void SetupChatInputWidget();
	
	//validation
	bool IsValidLocalController() const;

	// printing
	void CacheMessageString(const FString& InMessage);
	void PrintMessageString(const FString& InMessage);
	
	//Subsystem Binding
	void SetupSubsystem();
	void UnbindFromSubsystem();

	UFUNCTION()
	void HandleLocalSubsystemChatUpdated(const FChatMessageInfo& NewMessageInfo);
	

};
