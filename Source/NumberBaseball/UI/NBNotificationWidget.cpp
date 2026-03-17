// Fill out your copyright notice in the Description page of Project Settings.


#include "NBNotificationWidget.h"

#include "Components/TextBlock.h"

void UNBNotificationWidget::SetTextBlock(const FString& NotificationText)
{
	TextBlock_Notification->SetText(FText::FromString(NotificationText));
	UE_LOG(LogTemp,Warning,TEXT("UI"));
}
