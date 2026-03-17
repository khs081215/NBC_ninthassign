// Fill out your copyright notice in the Description page of Project Settings.


#include "NBPlayerState.h"

#include "Net/UnrealNetwork.h"
#include "NumberBaseball/Game/NBGameStateBase.h"

ANBPlayerState::ANBPlayerState()
{
	bReplicates = true;
}

FString ANBPlayerState::GetPlayerInfoString()
{
	FString PlayerInfoString = PlayerNameString + TEXT("(") + FString::FromInt(CurrentGuessCount) + TEXT("/") + FString::FromInt(MaxGuessCount) + TEXT(")");
	return PlayerInfoString;
}

void ANBPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, PlayerNameString);
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
	DOREPLIFETIME(ThisClass, IsTurnUsed);
	DOREPLIFETIME(ThisClass, IsReady);
}

int32 ANBPlayerState::GetCurrentGuessCount()
{
	return CurrentGuessCount;
}

//플레이어의 이름을 변경한다.
void ANBPlayerState::ServerRPCChangePlayerName_Implementation(const FString& NewName)
{
	if (GetWorld()==nullptr)
	{
		return;
	}
	ANBGameStateBase* NBGS=GetWorld()->GetGameState<ANBGameStateBase>();
	if (IsValid(NBGS) == true)
	{
		FString CombineString=PlayerNameString+FString(" had Changed NickName To ")+NewName;
		NBGS->MulticastRPCBroadcastNotificationMessage(CombineString);
		
		PlayerNameString=NewName;
	}
}

