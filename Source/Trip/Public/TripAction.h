// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "TripAction.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class TRIP_API UTripAction : public UObject
{
	GENERATED_BODY()
	
public:

	/// <summary>
	/// Starts the action
	/// </summary>
	void StartAction();
	
	/// <summary>
	/// Updates the action's progress
	/// </summary>
	/// <param name="DeltaTime">
	/// The current game time
	/// </param>
	/// <returns>
	/// Returns whether the action is completed
	/// </returns>
	bool UpdateAction(float DeltaTime);

	/// <summary>
	/// Pauses the action's progress
	/// </summary>
	void PauseAction();

	/// <summary>
	/// Sets the Action's Progress back to 0.
	/// </summary>
	void StopAction();

	/// <summary>
	/// Returns if the action is currently running
	/// </summary>
	/// <returns>
	/// Returns true if the action is running, returns false if not
	/// </returns>
	bool GetIsActionRunning() const;

	/// <summary>
	/// Returns whether the action is currently paused
	/// </summary>
	/// <returns>
	/// True if paused, false if not
	/// </returns>
	bool GetIsPaused() const;

protected:

	// Stores whether the action is currently running
	bool bIsActionRunning = false;

	// Stores the progress of the action (from 0 to 1)
	UPROPERTY(BlueprintReadOnly)
	float Progress = 0;

	// Stores the set interpolation speed for the progress
	const float InterpSpeed = 0.25;
};
