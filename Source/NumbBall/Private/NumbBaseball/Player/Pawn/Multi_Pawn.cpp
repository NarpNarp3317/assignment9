// Fill out your copyright notice in the Description page of Project Settings.


#include "NumbBaseball/Player/Pawn/Multi_Pawn.h"

#include "NumbBall/NumbBall.h"


AMulti_Pawn::AMulti_Pawn()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMulti_Pawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMulti_Pawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

