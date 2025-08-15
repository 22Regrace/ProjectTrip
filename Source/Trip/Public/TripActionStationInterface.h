// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TripActionStationInterface.generated.h"

UENUM(BlueprintType)
enum ActionState
{
	NO_ACTION,
	CHOPPING,
	WASHING_DISHES
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UTripActionStationInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class TRIP_API ITripActionStationInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	/// <summary>
	/// Checks whether all the conditions are met for the action to start for that station
	/// </summary>
	/// <returns></returns>
	UFUNCTION(BlueprintNativeEvent)
	bool CanActionStart();

	/// <summary>
	/// Checks whether an action is running
	/// </summary>
	/// <returns>
	/// Returns what action state the player is in, if any
	/// </returns>
	UFUNCTION(BlueprintNativeEvent)
	ActionState GetActionState() const;

	/// <summary>
	/// Checks whether the action is currently paused
	/// </summary>
	/// <returns>
	/// Returns true if paused, false if not
	/// </returns>
	UFUNCTION(BlueprintNativeEvent)
	bool GetIsActionPaused() const;

	/// <summary>
	/// Changes the state of the attached actor once the action timer is done
	/// </summary>
	UFUNCTION(BlueprintNativeEvent)
	void OnActionCompleted();
};
