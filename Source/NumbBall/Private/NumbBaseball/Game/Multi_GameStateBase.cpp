// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/Game/Multi_GameStateBase.h"

#include "Debug/LogCategories.h"


AMulti_GameStateBase::AMulti_GameStateBase()
{
	UE_LOG(Lifecycle_Log, Log, TEXT("AMulti_GameStateBase constructed"));//lifecycle check
	//MultiChatComponent=CreateDefaultSubobject<UGS_MultiChatComp>(TEXT("GS_MultiChatComp"));
}

void AMulti_GameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//DOREPLIFETIME(ThisClass, MultiChatComponent);
}

/*void AMulti_GameStateBase::MulticastRPCBroadcastLogState_Implementation(bool bIsLogIn,const FString& InNameString)
{
	if (HasAuthority())
		return;

	APlayerController* UncastedPC=UGameplayStatics::GetPlayerController(GetWorld(),0);
	if (!IsValid(UncastedPC))
		//cannot get player controller
		return;
	AMulti_PlayerController* MultiPC=Cast<AMulti_PlayerController>(UncastedPC);
	if (!IsValid(MultiPC))
		//cast failed
		return;
	
	UPC_MultiChatComponent* MultiChatComp=MultiPC->GetMultiChatComponent();
	if (!IsValid(MultiChatComp))
		//cannot get MultiChatComp
		return;

	FString LogInOrOut=bIsLogIn? TEXT("joined"):TEXT("left");
	FString NotificationString=FString::Printf(TEXT("%s has %s the game."),*InNameString, *LogInOrOut) ;
	MultiChatComp->SetAndPintMessageString(NotificationString);
}*/


