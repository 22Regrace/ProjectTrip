// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TripAICharacter.generated.h"

class UTripInteractionComponent;
class ATripStation;

UCLASS()
class TRIP_API ATripAICharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATripAICharacter();

	void Initialize(ATripStation* AITargetStation);

	UPROPERTY()
	ATripStation* TargetStation = nullptr;
};
