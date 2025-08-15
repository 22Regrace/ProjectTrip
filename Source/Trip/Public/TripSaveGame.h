// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TripSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class TRIP_API UTripSaveGame : public USaveGame
{
	GENERATED_BODY()

public:

	/// <summary>
	/// Contains the amount of stars for each level in a save file.
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	TArray<int32> StarCounts = {0, 0, 0};

	/// <summary>
	/// Contains the high score amount for each level in a save file.
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	TArray<int32> HighScores = {0, 0, 0};
};
