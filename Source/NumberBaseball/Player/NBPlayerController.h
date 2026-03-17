// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NBPlayerController.generated.h"


class UNBNotificationWidget;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FNotificationDelegate, const FString&, NotificationString);

/**
 * 
 */
UCLASS()
class NUMBERBASEBALL_API ANBPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	
	virtual void BeginPlay() override;
	
	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);
	
	
	UFUNCTION()
	void SetChatMessageString(FString Message);
	
	UFUNCTION(Client, Reliable)
	void SetNotificationText(const FString& NotificationString);
	
public:
	FNotificationDelegate NotificationDelegate;
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> ChatUIClass;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationUIClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> ChatUIInstance;
	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationUIInstance;

	UFUNCTION()
	void ClearNotification();
	
private:
	FTimerHandle FNotificationClearTimerHandle;
	
	UPROPERTY(EditAnywhere)
	float NotificationClearTime=5.0f;
};
