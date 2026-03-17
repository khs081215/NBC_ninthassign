// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NBPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class NUMBERBASEBALL_API ANBPlayerState : public APlayerState
{
	GENERATED_BODY()
	ANBPlayerState();
	
public:
	//플레이어 이름
	UPROPERTY(Replicated)
	FString PlayerNameString=TEXT("None");
	//현재 추론한 횟수
	UPROPERTY(Replicated)
	int32 CurrentGuessCount=0;
	//턴에 해당 플레이어가 행동했는지 여부
	UPROPERTY(Replicated)
	bool IsTurnUsed=false;
	//해당 플레이어가 준비중(관전중)인지 여부
	UPROPERTY(Replicated)
	bool IsReady=false;
	
	
	int32 MaxGuessCount=3;
	
	FString GetPlayerInfoString();
		
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
public:
	UFUNCTION(Server,Reliable)
	void ServerRPCChangePlayerName(const FString& NewName);
	
	UFUNCTION()
	int32 GetCurrentGuessCount();
	
	
};
