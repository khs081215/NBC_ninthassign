// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NBChatWidget.generated.h"

class ANBPlayerController;
class ANBPlayerState;
class ANBGameStateBase;
class UTextBlock;
class UProgressBar;
class UEditableTextBox;

/**
 * 
 */
UCLASS()
class NUMBERBASEBALL_API UNBChatWidget : public UUserWidget
{
	GENERATED_BODY()
	
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;
	
public:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_ChatInput;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_NickNameInput;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ProgressBar_RestTime;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_NowTurnPlayerName;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_PlayerName;
	
	
	UFUNCTION()
	void OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);
	UFUNCTION()
	void OnNickNameInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	
private:
	ANBGameStateBase* NBGS=nullptr;
	ANBPlayerState* NBPS=nullptr;
	ANBPlayerController* NBPC=nullptr;
	float RemainTurnTime;
	bool IsTurnEnd=false;
	
	void SetNickName();
};
