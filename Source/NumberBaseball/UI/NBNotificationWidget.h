// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NBNotificationWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class NUMBERBASEBALL_API UNBNotificationWidget : public UUserWidget
{
	GENERATED_BODY()
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Notification;
	
public:
	UFUNCTION()
	void SetTextBlock(const FString& NotificationText);
};
