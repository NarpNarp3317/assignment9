// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Multi_GameStateBase.generated.h"

//class UGS_MultiChatComp;
/**
 * 
 */
UCLASS()
class NUMBBALL_API AMulti_GameStateBase : public AGameStateBase
{
	GENERATED_BODY()
public:
	AMulti_GameStateBase();
	
protected:
	/*UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category="MultiChat")
	TObjectPtr<UGS_MultiChatComp> MultiChatComponent;*/
	// the component does not get replicated with the owner!!!!! fuck
	
public:

	//UGS_MultiChatComp* GetMultiChatComponent()const {return MultiChatComponent;};

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	/*UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLogState(bool bIsLogIn, const FString& InNameString=FString(TEXT("Temp: XXXXX")));*/
};
