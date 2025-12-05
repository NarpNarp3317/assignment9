// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ComponentActivationInterface.generated.h"

UINTERFACE()
class UComponentActivationInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * // this is for sharing interface for activation and deactivation
 */
class NUMBBALL_API IComponentActivationInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void ActivateComponent();
	virtual void ActivateComponent_Implementation(){/*empty for safety*/}

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void DeactivateComponent();
	virtual void DeactivateComponent_Implementation(){}
};
