// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TarotCardInfo.generated.h"

// Tarot Card Information
UENUM(Blueprintable)
enum class ETarotCard:uint8
{
	None=255 UMETA(DisplayName="None"),
	
	Fool=0 UMETA(DisplayName="Fool"),
	TheMagician=1 UMETA(DisplayName="TheMagician"),
	TheHighPriestess=2 UMETA(DisplayName="TheHighPriestess"),
	TheEmpress=3 UMETA(DisplayName="TheEmpress"),
	TheEmperor=4 UMETA(DisplayName="TheEmperor"),
	TheHierophant=5 UMETA(DisplayName="TheHierophant"),
	TheLovers=6 UMETA(DisplayName="TheLovers"),
	TheChariot=7 UMETA(DisplayName="TheChariot"),
	Strength=8 UMETA(DisplayName="Strength"),
	TheHermit=9 UMETA(DisplayName="TheHermit"),
	WheelOfFortune=10 UMETA(DisplayName="WheelOfFortune"),
	Justice=11 UMETA(DisplayName="Justice"),
	TheHandedMan=12 UMETA(DisplayName="TheHandedMan"),
	Death=13 UMETA(DisplayName="Death"),
	Temperance=14 UMETA(DisplayName="Temperance"),
	TheDevil=15 UMETA(DisplayName="TheDevil"),
	TheTower=16 UMETA(DisplayName="TheTower"),
	TheStar=17 UMETA(DisplayName="TheStar"),
	TheMoon=18 UMETA(DisplayName="TheMoon"),
	TheSun=19 UMETA(DisplayName="TheSun"),
	Judgement=20 UMETA(DisplayName="Judgement"),
	TheWorld=21 UMETA(DisplayName="TheWorld"),

	CardListEnd=22 UMETA(DisplayName="CardListEnd"),
	// this is only for getting the max count of the card
};

UENUM(Blueprintable)
enum class ETarotCardType:uint8
{
	None=255 UMETA(DisplayName="None"),

	Potential=0 UMETA(DisplayName="Potential"),// only fools
	Mind=1 UMETA(DisplayName="Mind"),//1~7
	Body=2 UMETA(DisplayName="Body"),//8~14
	Spirit=3 UMETA(DisplayName="Spirit"),//15~21
};

USTRUCT(BlueprintType)
struct FTarotCardStruct
{
	GENERATED_BODY()

	ETarotCard CardName=ETarotCard::None;// default before initialization
	ETarotCardType CardType=ETarotCardType::None;

	bool bIsForward=false;// is it facing forward or not
	
};

