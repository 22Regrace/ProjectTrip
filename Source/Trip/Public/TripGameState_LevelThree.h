// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripGameState_Level.h"
#include "TripGameState_LevelThree.generated.h"

class ATripStation;

/// <summary>
/// A struct to hold pairs of counters for use in swapping them later.
/// </summary>
USTRUCT(BlueprintType)
struct FCounterSwapPair
{
	GENERATED_BODY()

public:
	/// <summary>
	/// The first counter in the pair.
	/// </summary>
	UPROPERTY(EditInstanceOnly, Category = "Swappable Counter Pairs")
	ATripStation* FirstStation = nullptr;

	/// <summary>
	/// The second counter in the pair.
	/// </summary>
	UPROPERTY(EditInstanceOnly, Category = "Swappable Counter Pairs")
	ATripStation* SecondStation = nullptr;
};

UCLASS()
class TRIP_API ATripGameState_LevelThree : public ATripGameState_Level
{
	GENERATED_BODY()

protected:

	virtual void BeginPlay() override;

	/// <summary>
	/// An array of the pairs of counters to be swapped. This is set up in the BP of this level using a setup actor in the world.
	/// </summary>
	UPROPERTY(BlueprintReadWrite)
	TArray<FCounterSwapPair> SwappableCounters = {};

	/// <summary>
	/// The index in the SwappableCounters array of the current pair of counters to swap.
	/// </summary>
	int32 CounterPairIndex = 0;

	/// <summary>
	/// The time in seconds between each counter swap.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Counter Swapping")
	int32 TimeBetweenSwaps = 30;

	/// <summary>
	/// The timer handle for swapping the counters.
	/// </summary>
	UPROPERTY()
	FTimerHandle SwapTimerHandle;

	/// <summary>
	/// Swaps the two current counters from the SwappableCounters array.
	/// </summary>
	UFUNCTION()
	void SwapCounters();
	
	/// <summary>
	/// The particle system to play once these counters have been swapped.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Counter Swapping")
	UParticleSystem* SwapEffect = nullptr;

	/// <summary>
	/// The percentage of the level's completion at which the swapping should move from "easy mode" with only 1 swap to "hard mode" with multiple swaps.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Counter Swapping")
	float DifficultyChangePercentComplete = 0.4f;

	/// <summary>
	/// The amount of swaps to make in "easy mode".
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Counter Swapping")
	int32 EasyModeSwapAmount = 1;

	/// <summary>
	/// The amount of swaps to make in "hard mode."
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Counter Swapping")
	int32 HardModeSwapAmount = 3;
};
