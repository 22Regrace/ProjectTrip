// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TripInteractionComponent.generated.h"

class ATripStation;
enum ActionState;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TRIP_API UTripInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties.
	UTripInteractionComponent();

protected:

	/// <summary>
	/// Performs a sweep in front of the player to determine the closest interactable object.
	/// </summary>
	void FindBestInteractable();

	/// <summary>
	/// The distance away from the actor which the collision checking sweep is performed.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	float TraceDistance = 125.0f;
	
	/// <summary>
	/// The radius of the sphere which the actor sends out during the collision checking sweep.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	float TraceRadius = 25.0f;

	/// <summary>
	/// The channel the collision sweep checks for. Note: this should be a channel used only by interactable objects for proper functionality.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECC_GameTraceChannel1;

public:

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/// <summary>
	/// The actor that this component is currently focsued on, or null if there is none.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	AActor* FocusedActor = nullptr;

	/// <summary>
	/// Executes an interaction depnding on if there is a currently focused actor or not.
	/// </summary>
	void TogglePickUpInteract();

	/// <summary>
	/// Executes an interaction with an action station to start the associated action if possible.
	/// </summary>
	void ActionStationInteract();

	/// <summary>
	/// Gets whether the player is currently completing an action
	/// </summary>
	/// <returns>
	/// Returns an ActionState inidicating if the player is chopping, washing dishes, or not completing an action
	/// </returns>
	UFUNCTION(BlueprintCallable)
	TEnumAsByte<ActionState> GetActionState() const;

private:

	// The action station that the player is currently completing an action at. Will be nullptr if the player is not completing a focused action.
	UPROPERTY()
	TObjectPtr<ATripStation> CurrentActionStation = nullptr;
};
