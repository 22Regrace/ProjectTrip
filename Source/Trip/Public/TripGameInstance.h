// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "TripGameInstance.generated.h"

/// <summary>
/// A struct to hold an array representing the star threshold for each level.
/// </summary>
USTRUCT(BlueprintType)
struct FLevelStarThreshold
{
	GENERATED_BODY()

public:
	/// <summary>
	/// The star thresholds for a level, as an array for each star.
	/// </summary>
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TArray<int32> LevelStars = { 60, 140, 250 };
};

UCLASS()
class TRIP_API UTripGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	/// <summary>
	/// The current number of players in the game, set through the main menu.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NumPlayers = 1;

	/// <summary>
	/// An array representing the star thresholds of each level, accessible through a struct containing the threshold for each level.
	/// </summary>
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TArray<FLevelStarThreshold> StarThresholds = {};

	/// <summary>
	/// The score of the most recent level to be saved.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 CurrentScore = 0;

	/// <summary>
	/// The star amount of the most recent level to be saved.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 CurrentStars = 0;

	/// <summary>
	/// The level ID of the most recent level to be saved.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 NumCurrentLevel = 0;
};
