// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/UI/MultiChatInput.h"

#include "Components/EditableTextBox.h"
#include "NumbBaseball/ManagerComps/PC_MultiChatComponent.h"
#include "NumbBaseball/Player/Controller/Multi_PlayerController.h"

// log define
DEFINE_LOG_CATEGORY(MultiChatInput);

void UMultiChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	// add dynamic if it is not bound yet (done by meta=BindWidget)
	if (!EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, & UMultiChatInput::OnChatInputTextCommitted))
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &UMultiChatInput::OnChatInputTextCommitted);
	}
}

void UMultiChatInput::NativeDestruct()
{
	//cleanup
	EditableTextBox_ChatInput->OnTextCommitted.RemoveAll(this);// delete every dynamic before deletion
	
	Super::NativeDestruct();
}

void UMultiChatInput::OnChatInputTextCommitted(const FText& NewText, ETextCommit::Type CommitMethod)
{
	if (CommitMethod==ETextCommit::OnEnter)
	{
		APlayerController* UncastedPC=GetOwningPlayer();
		if (!IsValid(UncastedPC))
		{
			UE_LOG(MultiChatInput, Error, TEXT("UMultiChatInput::OnChatInputTextCommitted >> Invalid Owner PC"));
			return;
		}

		AMulti_PlayerController* OwnerPC=Cast<AMulti_PlayerController>(UncastedPC);
		if (!IsValid(OwnerPC))
		{
			UE_LOG(MultiChatInput, Error, TEXT("UMultiChatInput::OnChatInputTextCommitted >> Failed to cast into %s"),
				*UncastedPC->GetName());
			return;
		}

		UPC_MultiChatComponent* MultiChatComp=OwnerPC->GetMultiChatComponent();
		if (!MultiChatComp)
		{
			UE_LOG(MultiChatInput, Error,
				TEXT("UMultiChatInput::OnChatInputTextCommitted >> Invalid MultiChatComp"));
			return;
		}
		
		//valid MultiChatComp
		MultiChatComp->SetAndSendMessage(NewText.ToString());// store cached FString in MultiChatComp
		EditableTextBox_ChatInput->SetText(FText(/*empty*/));//clean up the typed text

		UE_LOG(MultiChatInput, Log,
				TEXT("UMultiChatInput::OnChatInputTextCommitted >> Text Committed : [%s]"),
				*NewText.ToString());
	}
}
