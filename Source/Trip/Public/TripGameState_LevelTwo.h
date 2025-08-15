// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripGameState_Level.h"
#include "TripGameState_LevelTwo.generated.h"


class ATripAICharacter;
class AAIController;
class ATripStation;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStationHasFoodTimerElapsed, ATripStation*, AITargetStation);

UCLASS()
class TRIP_API ATripGameState_LevelTwo : public ATripGameState_Level
{
	GENERATED_BODY()

	ATripGameState_LevelTwo();

public:
	// TSubclassOf variable to specify a subclass of ATripAICharacter
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TSubclassOf<AActor> AICharacterClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TSubclassOf<AAIController> AIControllerClass;

	UFUNCTION()
	void HandleStationHasFoodTimerElapsed(ATripStation* TargetStation);

	UPROPERTY(BlueprintAssignable)
	FOnStationHasFoodTimerElapsed OnStationHasFoodTimerElapsed;
};
