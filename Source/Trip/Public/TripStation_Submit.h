// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripStation_Submit.generated.h"

class ATripCharacter;

/**
 * 
 */
UCLASS()
class TRIP_API ATripStation_Submit : public ATripStation
{
	GENERATED_BODY()

protected:

	virtual void InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer) override;
	
};
