// Fill out your copyright notice in the Description page of Project Settings.


#include "NBGameStateBase.h"

#include "HeadMountedDisplayTypes.h"
#include "NBGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "NumberBaseball/Player/NBPlayerController.h"


ANBGameStateBase::ANBGameStateBase()
{
	bReplicates=true;
}

void ANBGameStateBase::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, EndTime);
	DOREPLIFETIME(ThisClass, TurnPlayerName);
}
//종료 시간만 변수복제를 하고, 서버에서 TurnTime만큼 시간이 지났다면, 시간이 종료되었음을 판정한다.
void ANBGameStateBase::TurnStart()
{
	if (HasAuthority()==true)
	{
		//변수복제
		EndTime=GetServerWorldTimeSeconds()+TurnTime;
		
		if (IsValid(GetWorld())==true)
		{
			GetWorld()->GetTimerManager().SetTimer(FTurnTimerHandle,this,&ThisClass::TimeOver,TurnTime,false);
		}
	}
}
//서버에서 시간이 지나 타임오버가 났을 경우 실행된다.
void ANBGameStateBase::TimeOver()
{
	if (IsValid(GetWorld())==false)
	{
		return;
	}
	AGameModeBase* GM=UGameplayStatics::GetGameMode(GetWorld());
	ANBGameModeBase* NBGM=Cast<ANBGameModeBase>(GM);
	if (IsValid(NBGM)==false)
	{
		return;
	}
	NBGM->TurnPlayerTimeOver();	
}


//전체 공지 메세지를 출력한다.
void ANBGameStateBase::MulticastRPCBroadcastNotificationMessage_Implementation(const FString& NotificationString)
{
	if (HasAuthority()==false)
	{
		APlayerController* PC=UGameplayStatics::GetPlayerController(GetWorld(),0);
		ANBPlayerController* NBPC=Cast<ANBPlayerController>(PC);
		if (IsValid(NBPC)==true)
		{
			NBPC->SetNotificationText(NotificationString);
		}
	}
}
//전체 채팅 메세지를 출력한다.
void ANBGameStateBase::MulticastRPCBroadcastChatMessage_Implementation(const FString& ChatMessageString)
{
	if (HasAuthority()==false)
	{
		UE_LOG(LogTemp,Warning,TEXT("%s"),*ChatMessageString);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, ChatMessageString);
		}
	}
}
