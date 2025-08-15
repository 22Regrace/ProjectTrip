// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripStation_PlateRespawn.generated.h"

class ATripHoldableActor_Plate;
class ATripCharacter;

/**
 * 
 */
UCLASS()
class TRIP_API ATripStation_PlateRespawn : public ATripStation
{
	GENERATED_BODY()

public:

	virtual void PostInitializeComponents() override;

protected:

	/// <summary>
	/// The interaction for when the player's hands are full and the station is empty. Note that nothing happens as the player should not be able to place items on this station.
	/// </summary>
	/// <param name="InstigatorCharacter"> The character instigating this interaction. </param>
	virtual void InteractStationEmptyHandsFull(ATripCharacter* InstigatorCharacter) override;

	/// <summary>
	/// The interaction for when the player's hands are empty and the station is empty, which should have the player take a plate from the stack.
	/// </summary>
	/// <param name="InstigatorCharacter"></param>
	virtual void InteractStationFullHandsEmpty(ATripCharacter* InstigatorCharacter) override;

	/// <summary>
	/// Respawns a plate onto this station.
	/// </summary>
	UFUNCTION()
	void RespawnPlate();

	/// <summary>
	/// The stack of plates currently stored on this station which the player can pick up.
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	TArray<ATripHoldableActor_Plate*> PlateStack = {};

	/// <summary>
	/// Controls whether this station returns plates as dirty or clean.
	/// </summary>
	UPROPERTY(EditAnywhere)
	bool bMakesPlatesDirty = true;
	
	/// <summary>
	/// The material to set the plate to once it becomes dirty.
	/// </summary>
	UPROPERTY(EditDefaultsOnly)
	UMaterial* DirtyPlateMaterial = nullptr;

};
