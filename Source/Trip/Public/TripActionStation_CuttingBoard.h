// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "TripActionStationInterface.h"
#include "TripActionStation_CuttingBoard.generated.h"

class UTripActionComponent;
enum ActionState;

/**
 * 
 */
UCLASS()
class TRIP_API ATripActionStation_CuttingBoard : public ATripStation, public ITripActionStationInterface
{
	GENERATED_BODY()
	
public:

	ATripActionStation_CuttingBoard();

	void PostInitializeComponents();

	/// <summary>
	/// Checks whether all the conditions are met for the action to start
	/// </summary>
	/// <returns>
	/// True if action can start, false if not
	/// </returns>
	bool CanActionStart_Implementation();

	/// <summary>
	/// The implemementation of the Interaction Interface's Interact function, which handles what occurs when a player interacts with this station.
	/// </summary>
	/// <param name="InstigatorPawn"> The instigator of the interaction as a pawn. </param>
	void TogglePickUpInteract_Implementation(APawn* InstigatorPawn);

	/// <summary>
	/// Checks whether chopping is currently running
	/// </summary>
	/// <returns>
	/// Returns the chopping ActionState if it is running and the no action state if not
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

	// The action component of the action stations
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UTripActionComponent> ActionComp = nullptr;

	/// <summary>
	/// Changes the state of the ingredient to chopped once the action is done
	/// </summary>
	UFUNCTION()
	void OnActionCompleted_Implementation();
};
