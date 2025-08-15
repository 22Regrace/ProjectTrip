// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripStation_TrashCan.generated.h"

/**
 * 
 */
UCLASS()
class TRIP_API ATripStation_TrashCan : public ATripStation
{
	GENERATED_BODY()
	
protected:

	/// <summary>
	/// The interact for a player holding an actor with this station when it is empty, which will remove the food from the player's held item.
	/// </summary>
	/// <param name="InstigatorPlayer"></param>
	virtual void InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer) override;
};
