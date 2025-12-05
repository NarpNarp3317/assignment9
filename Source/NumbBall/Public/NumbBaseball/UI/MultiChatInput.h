// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MultiChatInput.generated.h"

//forward declare
class UEditableTextBox;

//log
DECLARE_LOG_CATEGORY_EXTERN(MultiChatInput, Log, All);

/** this is UUserWidget for taking types from player
 * 
 */
UCLASS()
class NUMBBALL_API UMultiChatInput : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_ChatInput;


public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	UFUNCTION()
	void OnChatInputTextCommitted(const FText& NewText, ETextCommit::Type CommitMethod);
};
