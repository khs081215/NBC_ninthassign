// Fill out your copyright notice in the Description page of Project Settings.


#include "NBPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "NumberBaseball/Game/NBGameModeBase.h"
#include "NumberBaseball/UI/NBChatWidget.h"
#include "NumberBaseball/UI/NBNotificationWidget.h"



void ANBPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (IsLocalController() == false)
	{
		return;
	}
	//마우스 커서를 보이게 하고, InputMode로 전환한다.
	bShowMouseCursor=true;
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);
	
	
	if (IsValid(ChatUIClass))
	{
		ChatUIInstance = CreateWidget<UNBChatWidget>(this, ChatUIClass);
		ChatUIInstance->AddToViewport();
	}
	if (IsValid(NotificationUIClass))
	{
		if (NotificationUIClass->IsChildOf(UNBNotificationWidget::StaticClass())==false)
		{
			return;
		}
		
		NotificationUIInstance = CreateWidget<UNBNotificationWidget>(this, NotificationUIClass);
		UNBNotificationWidget* NotificationWidget=Cast<UNBNotificationWidget>(NotificationUIInstance);
		
		if (IsValid(NotificationWidget))
		{
			NotificationWidget->AddToViewport();
		}
		if (NotificationDelegate.IsAlreadyBound(NotificationWidget, &UNBNotificationWidget::SetTextBlock) == false)
		{
			NotificationDelegate.AddDynamic(NotificationWidget, &UNBNotificationWidget::SetTextBlock);
		}
		
		SetNotificationText(TEXT("Connected To Server"));
	}
	
}

void ANBPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ANBGameModeBase* NBGM = Cast<ANBGameModeBase>(GM);
		if (IsValid(NBGM) == true)
		{
			NBGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}



void ANBPlayerController::SetChatMessageString(FString Message)
{
	ServerRPCPrintChatMessageString(Message);
}
//각 클라이언트에서 공지 메세지를 띄우고, 일정 시간이 지나면, 내용을 지운다.
void ANBPlayerController::SetNotificationText_Implementation(const FString& NotificationString)
{
	NotificationDelegate.Broadcast(NotificationString);
	
	if (NotificationString.IsEmpty() == false)
	{
		if (GetWorld()!=nullptr)
		{
			GetWorld()->GetTimerManager().SetTimer(FNotificationClearTimerHandle,this,&ThisClass::ClearNotification,NotificationClearTime,false);
		}
	}
}
//공지 메세지를 지운다.
void ANBPlayerController::ClearNotification()
{
	NotificationDelegate.Broadcast(FString(""));
}

