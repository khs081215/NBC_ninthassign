// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NBGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class NUMBERBASEBALL_API ANBGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
	ANBGameStateBase();
	
public:
	float TurnTime=30.0f;
	
	UPROPERTY(Replicated)
	float EndTime=0.0f;
	
	UPROPERTY(Replicated)
	FString TurnPlayerName=FString("");
	
	FTimerHandle FTurnTimerHandle;
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void TurnStart();
	
	void TimeOver();
	
	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastNotificationMessage(const FString& NotificationString = FString(TEXT("XXXXXXX")));
	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastChatMessage(const FString& ChatMessageString = FString(TEXT("XXXXXXX")));
};
