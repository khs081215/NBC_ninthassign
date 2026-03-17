// Fill out your copyright notice in the Description page of Project Settings.


#include "NBChatWidget.h"

#include "Components/EditableTextBox.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "NumberBaseball/Game/NBGameStateBase.h"
#include "NumberBaseball/Player/NBPlayerController.h"
#include "NumberBaseball/Player/NBPlayerController.h"
#include "NumberBaseball/Player/NBPlayerState.h"

void UNBChatWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
	if (EditableTextBox_NickNameInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnNickNameInputTextCommitted) == false)
	{
		EditableTextBox_NickNameInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnNickNameInputTextCommitted);
	}
	
	//NBGS 캐싱
	if (IsValid(NBGS)==false&&GetWorld()!=nullptr)
	{
		NBGS=GetWorld()->GetGameState<ANBGameStateBase>();
		if (IsValid(NBGS) == false)
		{
			return;
		}
	}
	
	
}

//플레이어 이름을 설정하고, 프로그레스 바를 설정한다.
void UNBChatWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (IsValid(NBGS)==false&&GetWorld()!=nullptr)
	{
		NBGS=GetWorld()->GetGameState<ANBGameStateBase>();
		if (IsValid(NBGS) == false)
		{
			return;
		}
	}
	if (FMath::IsNearlyZero(NBGS->EndTime)||NBGS->EndTime<NBGS->GetServerWorldTimeSeconds())
	{
		if (IsTurnEnd==true)
		{
			return;
		}
	}
	
	//EndTime을 복제했으므로, 현재 서버 시간과 비교해서 남은 시간을 계산한다.
	RemainTurnTime=NBGS->EndTime-NBGS->GetServerWorldTimeSeconds();
	float Percent=FMath::Clamp(RemainTurnTime/NBGS->TurnTime,0.0f,1.0f);
	ProgressBar_RestTime->SetPercent(Percent);
	TextBlock_NowTurnPlayerName->SetText(FText::FromString(NBGS->TurnPlayerName));
	//닉네잉을 설정한다.
	SetNickName();

	UE_LOG(LogTemp,Error,TEXT("%s"),*NBGS->TurnPlayerName);
	
	
	if (FMath::IsNearlyZero(Percent))
	{
		IsTurnEnd=true;
	}
	else if (IsTurnEnd==true)
	{
		IsTurnEnd=false;
	}
	
}

void UNBChatWidget::NativeDestruct()
{
	Super::NativeDestruct();
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
	if (EditableTextBox_NickNameInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnNickNameInputTextCommitted) == true)
	{
		EditableTextBox_NickNameInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnNickNameInputTextCommitted);
	}
}

void UNBChatWidget::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ANBPlayerController* OwningNBPlayerController = Cast<ANBPlayerController>(OwningPlayerController);
			if (IsValid(OwningNBPlayerController) == true)
			{
				OwningNBPlayerController->SetChatMessageString(Text.ToString());

				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}	
}

void UNBChatWidget::OnNickNameInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			NBPC = Cast<ANBPlayerController>(OwningPlayerController);
			if (IsValid(NBPC) == true)
			{
				UE_LOG(LogTemp,Warning,TEXT("NBPCValid"));
				if (IsValid(NBPS)==false)
				{
					NBPS=NBPC->GetPlayerState<ANBPlayerState>();
				}
				if (IsValid(NBPS) == true)
				{
					UE_LOG(LogTemp,Warning,TEXT("NBPsValid"));
					NBPS->ServerRPCChangePlayerName(Text.ToString());
				}
			}
		}
	}	
}

void UNBChatWidget::SetNickName()
{
	//캐싱이 되지 않았다면 캐싱하고, 캐싱했는데도 Valid하지 않다면 return 한다.
	if (IsValid(NBPC)==false)
	{
		NBPC=Cast<ANBPlayerController>(GetOwningPlayer());
	}
	if (IsValid(NBPC) == false)
	{
		return;
	}
	//캐싱이 되지 않았다면 캐싱하고, 캐싱했는데도 Valid하지 않다면 return 한다.
	if (IsValid(NBPS)==false)
	{
		NBPS=NBPC->GetPlayerState<ANBPlayerState>();
	}
	if (IsValid(NBPS) == true)
	{
		UE_LOG(LogTemp,Warning,TEXT("NBPsValid"));
		TextBlock_PlayerName->SetText(FText::FromString(NBPS->PlayerNameString));
	}
}
