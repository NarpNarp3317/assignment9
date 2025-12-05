// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NumbBaseball/Card/TarotCardInfo.h"

#include "Multi_GameModeBase.generated.h"

/**
 * 
 */

class UMultiChatSubsystem;
// forward Declare
class AMulti_PlayerState;
class AMulti_GameStateBase;
class AMulti_PlayerController;

//Log
DECLARE_LOG_CATEGORY_EXTERN(GameMode_Log, Log, All);

// Card Answer
USTRUCT(BlueprintType)
struct FAnswerStruct
{
	GENERATED_BODY()
	
	int32 StrikeCount=0;
	int32 BallCount=0;
};


UCLASS()
class NUMBBALL_API AMulti_GameModeBase : public AGameModeBase
{
	
	GENERATED_BODY()
public:
	AMulti_GameModeBase();
protected:
	virtual void BeginPlay() override;
	
//--------------------------------------------------------------------------------------------------------------------//
	///======= MultiChat =======//
public:
	/*void PrintChatMessageString(AMulti_PlayerController* MultPC, const FString& InMessage);
	bool HandleIfValidCheatCode(const FString& InMessage);*/
	//
	//--> MultiChat is now managed on MultiChatSubsystem
	
//--------------------------------------------------------------------------------------------------------------------//
	///======= Log State =======//
#pragma region LogIn LogOut

public:
	virtual void OnPostLogin(AController* NewPlayer) override;// after login
	
	virtual void Logout(AController* Exiting) override;// on logout



	
private:
	bool GetInfoForLogState(
		AController* PlayerController,
		AMulti_PlayerController*& MultController,
		AMulti_PlayerState*& MultPlayerState,
		UMultiChatSubsystem*& MultiChatSubsystem
		) const;
	
//--------------------------------------------------------------------------------------------------------------------//	
#pragma endregion

// Number Baseball Game Rule & Logics
#pragma region GamePlay Rule & Logics
	
public:
	int32 AnswerCardCount=3;// how many card for the answer
	
protected:
	TArray<ETarotCard> CardList;
	TArray<ETarotCard> GeneratedAnswer;
	
	TArray<TObjectPtr<AMulti_PlayerController>> EveryPlayerController;
	
public:
	
	TArray<ETarotCard> GenerateRandomAnswer();

	void JudgeGivenAnswer(const FAnswerStruct& InAnswer);
	void IncrementGuessCount(APlayerController* InPC);

protected:
	void PopulateEveryCardList();// TODO: add filter param to limit the range or maybe random
	void PopulateCardListWithFilters(TSet<ETarotCardType> TypeList);


	
#pragma endregion
//--------------------------------------------------------------------------------------------------------------------//
};
