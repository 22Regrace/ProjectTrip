// Fill out your copyright notice in the Description page of Project Settings.


#include "TripGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "TripSaveGame.h"
#include "TripGameState_Level.h"
#include "GameFramework/GameStateBase.h"

void ATripGameModeBase::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	LoadSaveGame();
}

void ATripGameModeBase::WriteSaveGame()
{
	UE_LOG(LogTemp, Log, TEXT("Game is being saved"));
	ATripGameState_Level* CurrentLevelGameState = GetGameState<ATripGameState_Level>();
	if (ensure(CurrentLevelGameState))
	{
		CurrentLevelGameState->SaveGameState(CurrentSaveGame);
	}

	UGameplayStatics::SaveGameToSlot(CurrentSaveGame, SlotName, SaveSlotIndex);
}

void ATripGameModeBase::LoadSaveGame()
{
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SaveSlotIndex))
	{
		CurrentSaveGame = Cast<UTripSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, SaveSlotIndex));
		if (!ensure(CurrentSaveGame))
		{
			UE_LOG(LogTemp, Warning, TEXT("Save game data not loaded."));
			return;
		}
	}
	else
	{
		//Creates a new save game
		CurrentSaveGame = Cast<UTripSaveGame>(UGameplayStatics::CreateSaveGameObject(UTripSaveGame::StaticClass()));

		UE_LOG(LogTemp, Display, TEXT("Created new save game data"));
	}
}
