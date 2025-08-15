// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripActionStationInterface.h"
#include "TripActionStation_Sink.generated.h"

class ATripHoldableActor_Plate;
class UTripActionComponent;

/**
 * 
 */
UCLASS()
class TRIP_API ATripActionStation_Sink : public ATripStation, public ITripActionStationInterface
{
	GENERATED_BODY()

public:

	ATripActionStation_Sink();

	void PostInitializeComponents();

	/// <summary>
	/// Checks whether all the conditions are met for the action to start
	/// </summary>
	/// <returns>
	/// True if the action can start, false if not
	/// </returns>
	bool CanActionStart_Implementation();

	/// <summary>
	/// The implementation of the Interaction Interface's Interact function, which handles what occurs when a player interacts with this station.
	/// </summary>
	/// <param name="InstigatorPawn"> The instigator of the interaction as a pawn. </param>
	void TogglePickUpInteract_Implementation(APawn* InstigatorPawn);

	/// <summary>
	/// Checks whether washing dishes is currently running
	/// </summary>
	/// <returns>
	/// Returns the washing dishes ActionState if it is running and the no action state if not
	/// </returns>
	ActionState GetActionState_Implementation() const;

	/// <summary>
	/// Checks whether the action is currently paused
	/// </summary>
	/// <returns>
	/// Returns true if paused, false if not
	/// </returns>
	bool GetIsActionPaused_Implementation() const;

protected:

	virtual void InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorCharacter) override;

	virtual void InteractStationEmptyHandsFull(ATripCharacter* InstigatorCharacter) override;

	// The action component of the action stations
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UTripActionComponent> ActionComp = nullptr;

	/// <summary>
	/// Changes the state of the plate to clean once the action is completed
	/// </summary>
	UFUNCTION()
	void OnActionCompleted_Implementation();	

	/// <summary>
	/// The stack of plates currently stored on this station which the player can pick up.
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	TArray<ATripHoldableActor_Plate*> PlateStack = {};

	/// <summary>
	/// The material to set the plate to once it becomes cleaned.
	/// </summary>
	UPROPERTY(EditDefaultsOnly)
	UMaterial* CleanPlateMaterial = nullptr;

};
