// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Engine/DataTable.h"
#include "TripGameModeBase.generated.h"

class UTripSaveGame;
class UTripFoodData;
class UTripTicketData;
class UTripScore;

USTRUCT(BlueprintType)
struct FFoodTableRow : public FTableRowBase
{
	GENERATED_BODY()

public:

	/// <summary>
	/// Holds the static mesh, active gameplaytags, and blocked gameplaytags for any given FoodActor.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTripFoodData* FoodActorData;

};


USTRUCT(BlueprintType)
struct FTicketDataTableRow : public FTableRowBase
{
	GENERATED_BODY()

public:

	/// <summary>
	/// Holds the gameplaytags a ticket
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTripTicketData* TicketData;

};

UCLASS()
class TRIP_API ATripGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:

	void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	/// <summary>
	/// Saves the data off from the current game state if able. Saves updated data to a file.
	/// </summary>
	UFUNCTION(BlueprintCallable, Category = "SaveGame")
	void WriteSaveGame();

	/// <summary>
	/// Loads the saves from the previous game if there are any. If not, a save file is created.
	/// </summary>
	UFUNCTION(BlueprintCallable, Category = "SaveGame")
	void LoadSaveGame();

protected:

	/// <summary>
	/// The index of which save slot the file should save to under the slotname
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	int32 SaveSlotIndex = 0;

	/// <summary>
	/// The name of the slot to be stored in when saved to files (Currently DefaultUser)
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	FString SlotName = "SaveGame_01";

	/// <summary>
	/// The collection of stars and highscores saved from the game.
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	UTripSaveGame* CurrentSaveGame = nullptr;
};
