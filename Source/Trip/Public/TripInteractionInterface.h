// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TripInteractionInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UTripInteractionInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class TRIP_API ITripInteractionInterface
{
	GENERATED_BODY()

public:

	/// <summary>
	/// The interface's function for interaction with any classes which implement this interface.
	/// </summary>
	/// <param name="InstigatorPawn"></param>
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TogglePickUpInteract(APawn* InstigatorPawn);

	/// <summary>
	/// Highlights all the materials (That contain a HighlightColor param) of the Mesh
	/// </summary>
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void HighlightFocusedActor();

	/// <summary>
	/// Stops the highlights on the materials of the mesh
	/// </summary>
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void StopHighlightFocusedActor();
};
