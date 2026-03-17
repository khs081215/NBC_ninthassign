// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBGameModeBase.generated.h"

class ANBGameStateBase;
class ANBPlayerState;
class ANBPlayerController;
/**
 * 
 */

UCLASS()
class NUMBERBASEBALL_API ANBGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	
	virtual void OnPostLogin(AController* NewPlayer) override;
	
	virtual void Logout(AController* ExitingPlayerController) override;
	
	void PrintChatMessageString(ANBPlayerController* NBPlayerController,const FString& InChatMessageString);
	
	void NextTurn();
	
	void TurnPlayerTimeOver();

private:
	int32 AllPlayerControllerNum=0;
	
	int32 NoChancePlayerNum=0;
	
	bool IsGameStarted=false;
	
	FString SecretNumberString="";
	
	ANBGameStateBase* NBGS;
	
	int32 NowTurnGameControllerIndex=0;
	
	UPROPERTY()
	TArray<ANBPlayerController*> GamePlayingControllers;
	
	UPROPERTY()
	TArray<ANBPlayerController*> LogOutingControllers;
	
	void MakeSecretNumberString();
	
	void ResetGame();
	
	void SetAllNotification(FString NotificationString);
	
	bool JudgeThisMessage(const FString& Message);
	
	FString JudgeBaseBallNumber(const FString& Message);
	
	void TurnStart();
	
	void GameStart();
	
	void JudgeGuessLogic(ANBPlayerState* NBPS);

	enum ETurnState
	{
		Waiting,
		GameStarted
	};
	
	ETurnState TurnState;
	
	
};
