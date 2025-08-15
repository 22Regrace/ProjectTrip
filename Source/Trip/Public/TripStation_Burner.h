// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripStation_Burner.generated.h"

/**
 * 
 */
UCLASS()
class TRIP_API ATripStation_Burner : public ATripStation
{
	GENERATED_BODY()

public:

	/// <summary>
	/// Checks whether the actor being set down is a pot, and if so starts the pot action
	/// </summary>
	/// <param name="NewActor">
	/// The actor being placed down on the burner
	/// </param>
	void SetAttachedActor(ATripHoldableActor* NewActor);// override;

protected:

	/// <summary>
	/// Checks whether the actor being removed is a pot, and if so pauses the pot action
	/// </summary>
	void RemoveAttachedActor();// override;
};
