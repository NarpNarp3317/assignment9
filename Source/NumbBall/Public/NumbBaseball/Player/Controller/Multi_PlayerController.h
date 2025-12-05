// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "Multi_PlayerController.generated.h"

/**
 * 
 */

//forward
class UPC_MultiChatComponent;

// log
DECLARE_LOG_CATEGORY_EXTERN(MultiPlayerController, Log, All);

UCLASS()
class NUMBBALL_API AMulti_PlayerController : public APlayerController
{
public:
	AMulti_PlayerController();
	
	GENERATED_BODY()
protected:
	
	// ManagerComponents
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MultiChat")
	TObjectPtr<UPC_MultiChatComponent> MultiChatComponent;


	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
public:
	//Manager Getter
	UPC_MultiChatComponent* GetMultiChatComponent()const { return MultiChatComponent; }
	
private:
	void ActivateManagerComponents();
	void DeactivateManagerComponents();
	

};
