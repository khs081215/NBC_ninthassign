// Fill out your copyright notice in the Description page of Project Settings.


#include "NBGameModeBase.h"

#include "EngineUtils.h"
#include "NBGameStateBase.h"
#include "NumberBaseball/Player/NBPlayerController.h"
#include "NumberBaseball/Player/NBPlayerState.h"

void ANBGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	MakeSecretNumberString();
	TurnState=ETurnState::Waiting;
	//NBGS를 캐싱한다.
	NBGS=GetGameState<ANBGameStateBase>();
}

void ANBGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);
	ANBPlayerController* NBPC=Cast<ANBPlayerController>(NewPlayer);
	ANBPlayerState* NBPS=NBPC->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPC)==false||IsValid(NBPS)==false)
	{
		return;
	}
	AllPlayerControllerNum++;
	
	//현재 게임 진행중이 아니라면, 서버에 연결한다.
	if (TurnState==ETurnState::Waiting)
	{
		NBPC->SetNotificationText(TEXT("Connected To Server"));
	}
	//현재 이미 게임 진행중이라면 게임을 관전한다.
	else
	{
		NBPC->SetNotificationText(TEXT("Game is Playing. Please Wait."));
		NBPS->IsReady=true;
	}
	//로그아웃한 플레이어가 재접속하면, 로그아웃한 플레이어 컨트롤러 목록에서 지운다.
	if (LogOutingControllers.Contains(NBPC)==true)
	{
		LogOutingControllers.Remove(NBPC);
	}
	//최초 2명 이상이 모이면 게임을 시작한다.
	if (TurnState==ETurnState::Waiting&&AllPlayerControllerNum>=2)
	{
		GameStart();
	}
	//초기 플레이어이름은 Player+숫자로 구성된다.
	NBPS->PlayerNameString=FString("Player")+FString::FromInt(AllPlayerControllerNum);
	
	
}

void ANBGameModeBase::Logout(AController* ExitingPlayerController)
{
	ANBPlayerController* NBPC=Cast<ANBPlayerController>(ExitingPlayerController);
	
	if (IsValid(NBPC)==true)
	{
		AllPlayerControllerNum--;
	}
	ANBPlayerState* NBPS=NBPC->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPS)==true)
	{
		FString PlayerNameString=NBPS->PlayerNameString;
		FString CombineString=PlayerNameString+FString(" Has Left");
		SetAllNotification(CombineString);
	}
	bool IsResetGame=false;
	//게임 중인 플레이어가 접속을 종료하면 리셋하고 처음부터 다시 시작한다.
	if (GamePlayingControllers.Contains(NBPC))
	{
		GamePlayingControllers.Remove(NBPC);
		IsResetGame=true;
	}
	//접속 중단한 PC 배열에 추가한다.
	LogOutingControllers.Add(NBPC);
	
	Super::Logout(ExitingPlayerController);
	
	//리셋은 로그아웃이 완료된 후에 실행한다.
	if (IsResetGame==true)
	{
		ResetGame();
	}
}

//숫자가 중복되지 않는 3자리 숫자 문자열을 만든다.
void ANBGameModeBase::MakeSecretNumberString()
{
	int32 firstnum=FMath::RandRange(1,9);
	int32 secondnum;
	int32 thirdnum;
	while (true)
	{
		secondnum=FMath::RandRange(1,9);
		if (firstnum!=secondnum)
		{
			break;
		}
	}
	while (true)
	{
		thirdnum=FMath::RandRange(1,9);
		if (firstnum!=thirdnum&&secondnum!=thirdnum)
		{
			break;
		}
	}
	SecretNumberString=FString::FromInt(firstnum*100+secondnum*10+thirdnum);
	UE_LOG(LogTemp,Error,TEXT("%s"),*SecretNumberString);	
}

//전체의 GuessCount를 초기화하고, SecretNumber를 새로 만든다.
void ANBGameModeBase::ResetGame()
{
	for (TActorIterator<ANBPlayerState> It(GetWorld()); It; ++It)
	{
		ANBPlayerState* NBPS = *It;
		if (IsValid(NBPS)==true)
		{
			NBPS->CurrentGuessCount=0;
		}
	}
	MakeSecretNumberString();
	NoChancePlayerNum=0;
	GameStart();
}
//전체 공지를 표시한다.
void ANBGameModeBase::SetAllNotification(FString NotificationString)
{
	if (IsValid(NBGS)==true)
	{
		NBGS->MulticastRPCBroadcastNotificationMessage(NotificationString);
	}
}

//글자수가 3개이고, 각 글자가 '0'~'9'인 경우를 제외하면, 전부 채팅으로 처리한다.
//또한, 숫자가 중복인 경우에도 채팅으로 처리한다.
bool ANBGameModeBase::JudgeThisMessage(const FString& Message)
{
	if (Message.Len()==3)
	{
		for (int32 i=0;i<3;i++)
		{
			if (Message[i]>='0'&&Message[i]<='9')
			{
				continue;
			}
			else
			{
				return false;
			}
		}
		if (Message[0]==Message[1]||Message[0]==Message[2]||Message[1]==Message[2])
		{
			return false;
		}
		
		return true;
	}
	return false;
}
//사용자가 입력한 숫자의 판정을 진행한다.
FString ANBGameModeBase::JudgeBaseBallNumber(const FString& Message)
{
	int32 StrikeNum=0;
	int32 BallNum=0;
	
	for (int32 i=0;i<3;i++)
	{
		if (SecretNumberString.GetCharArray().Contains(Message[i])==true)
		{
			if (SecretNumberString[i]==Message[i])
			{
				StrikeNum++;
			}
			else
			{
				BallNum++;
			}
		}
	}
	if (StrikeNum==0&&BallNum==0)
	{
		return FString("OUT");
	}
	return FString::Printf(TEXT("%d S / %d B"),StrikeNum,BallNum);
}
//현재 턴의 대상 플레이어를 표시한다.
void ANBGameModeBase::TurnStart()
{
	if (IsValid(NBGS)==false||IsValid(GamePlayingControllers[NowTurnGameControllerIndex])==false||GamePlayingControllers[NowTurnGameControllerIndex]->GetPlayerState<ANBPlayerState>()==nullptr)
	{
		return;	
	}
	
	NBGS->TurnPlayerName=GamePlayingControllers[NowTurnGameControllerIndex]->GetPlayerState<ANBPlayerState>()->PlayerNameString;
	NBGS->TurnStart();
}
//턴의 대상을 다음 PlayerController로 넘긴다.
void ANBGameModeBase::NextTurn()
{
	NowTurnGameControllerIndex++;
	if (NowTurnGameControllerIndex>=GamePlayingControllers.Num())
	{
		NowTurnGameControllerIndex=0;
	}
	SetAllNotification(FString("Turn Changed!"));
	TurnStart();
}


//로그아웃한 PlayerController를 제외하고, 나머지 모든 PlayerController를 받아 게임을 플레이하는 TArray에 넣는다.
void ANBGameModeBase::GameStart()
{
	NowTurnGameControllerIndex=0;
	GamePlayingControllers.Empty();
	for (TActorIterator<ANBPlayerController> It(GetWorld()); It; ++It)
	{
		ANBPlayerController* NBPC = *It;
		if (IsValid(NBPC) == true)
		{
			//로그아웃한 컨트롤러는 제외
			if (LogOutingControllers.Contains(NBPC)==true)
			{
				continue;
			}
			
			GamePlayingControllers.Add(NBPC);
			
			//관전중인 컨트롤러를 준비시킨다.
			ANBPlayerState* NBPS=NBPC->GetPlayerState<ANBPlayerState>();
			if (IsValid(NBPS))
			{
				NBPS->IsReady=false;
			}
		}
	}
	TurnState=ETurnState::GameStarted;
	TurnStart();
}
//플레이어의 턴이 시간 초과로 끝났을 시 GuessCount를 증가시키고, 턴을 넘긴다.
void ANBGameModeBase::TurnPlayerTimeOver()
{	
	ANBPlayerState* NBPS=GamePlayingControllers[NowTurnGameControllerIndex]->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPS) == false||IsValid(NBGS)==false)
	{
		return;
	}
	//GuessCount를 증가
	NBPS->CurrentGuessCount++;
	FString CombineString=NBPS->PlayerNameString+FString(" : ")+FString("Time Over! ")+FString::Printf(TEXT(" : Used GuessCount(%d/3)"),NBPS->GetCurrentGuessCount());
	NBGS->MulticastRPCBroadcastChatMessage(CombineString);
	JudgeGuessLogic(NBPS);
}
//GuessCount 증가 이후, 무승부 및 턴 전환 등의 판정을 진행한다
void ANBGameModeBase::JudgeGuessLogic(ANBPlayerState* NBPS)
{
	//정답을 맞히지 못한 상태로 기회를 소진했다면, 기회 없는 플레이어 수를 1개 늘린다.
	if (NBPS->GetCurrentGuessCount()==3)
	{
		NoChancePlayerNum++;
		//모두 기회를 소진했다면, 무승부로 한다.
		if (NoChancePlayerNum==GamePlayingControllers.Num())
		{
			SetAllNotification(FString(" Draw!"));
			ResetGame();
		}
		else
		{
			//다음 차례로 넘긴다.
			NextTurn();
		}
	}
	else
	{
		//다음 차례로 넘긴다.
		NextTurn();
	}
}
//클라이언트가 입력된 메세지를 조건에 따라 표시한다.
void ANBGameModeBase::PrintChatMessageString(ANBPlayerController* NBPlayerController,const FString& InChatMessageString)
{
	ANBPlayerState* NBPS=NBPlayerController->GetPlayerState<ANBPlayerState>();
	if (IsValid(NBPS)==false||IsValid(NBGS)==false)
	{
		return;
	}
	
	FString CombineString;
	
	//기다리고 있는 유저의 채팅을 막는다.
	if (NBPS->IsReady==true)
	{
		NBPlayerController->SetNotificationText(FString("Please Wait for Game Finished."));
		return;
	}
	
	
	//채팅 메세지가 숫자 야구용 메세지인지, 아닌지 판단하는 if문
	if (JudgeThisMessage(InChatMessageString))
	{
		//자기 턴이 아닌 유저가 숫자야구 도전을 하면 막는다.
		if (GamePlayingControllers[NowTurnGameControllerIndex]!=NBPlayerController)
		{
			NBPlayerController->SetNotificationText(FString("It's Not Your Turn."));
			return;
		}
		
		//이미 모든 기회를 소진했다면 막는다.
		if (NBPS->GetCurrentGuessCount()==3)
		{
			NBPlayerController->SetNotificationText(NBPS->PlayerNameString+FString(" Have No Chance."));
			return;
		}
		
		//GuessCount를 증가
		NBPS->CurrentGuessCount++;
		
		FString ResultString=JudgeBaseBallNumber(InChatMessageString);
		
		CombineString=NBPS->PlayerNameString+FString(" : ")+InChatMessageString+FString(" -> ")+ResultString+FString::Printf(TEXT(" : Used GuessCount(%d/3)"),NBPS->GetCurrentGuessCount());
		//정답을 맞췄을 경우
		if (ResultString==FString("3 S / 0 B"))
		{
			SetAllNotification(NBPS->PlayerNameString+FString(" Is Winner!"));
			ResetGame();
			return;
		}
		JudgeGuessLogic(NBPS);
	}
	//채팅을 입력했을 경우
	else
	{
		CombineString=NBPS->PlayerNameString+FString(" : ")+InChatMessageString;
		NBPlayerController->SetNotificationText(TEXT("다시 입력해주세요"));
		
	}
	NBGS->MulticastRPCBroadcastChatMessage(CombineString);
}
