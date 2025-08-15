// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripHoldableActor.h"
#include "TripHoldableActor_Plate.generated.h"

/**
 * 
 */
UCLASS()
class TRIP_API ATripHoldableActor_Plate : public ATripHoldableActor
{
	GENERATED_BODY()
	
public:

	ATripHoldableActor_Plate();

	/// <summary>
	/// Getter for the current order actor held by the plate.
	/// </summary>
	/// <returns> The held actor, null if no actor is held. </returns>
	UFUNCTION(BlueprintCallable)
	ATripHoldableActor* GetFoodActor() const;

	/// <summary>
	/// Setter for the current order held by the plate
	/// </summary>
	/// <returns> true if successfully set Actor, false if failed </returns>
	UFUNCTION(BlueprintCallable)
	virtual bool SetFoodActor(ATripHoldableActor_Food* NewFoodActor);

	/// <summary>
	/// Checks if the plate currently possesses a FoodActor
	/// </summary>
	/// <returns> true if plate has food, false if plate does not have food</returns>
	UFUNCTION(BlueprintCallable)
	bool PlateHasFood();

	/// <summary>
	/// Clears the HeldFood
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ClearHeldFood();

	/// <summary>
	/// Attempts to combine this actor with another actor to create an order.
	/// </summary>
	/// <param name="CombineActor"> The other HoldableActor to combine this object with. </param>
	/// <returns> True if the two actors were successfully combined. </returns>
	UFUNCTION(BlueprintCallable)
	virtual bool CombinePlates(ATripHoldableActor_Plate* CombineActor);

	/// <summary>
	/// Destroys the FoodActor
	/// </summary>
	virtual void DeleteFoodActor() override;

	/// <summary>
	/// Returns the plate actor to its actor pool, or destroys it if there is not one.
	/// </summary>
	void DeletePlateActor();

	/// <summary>
	/// The implemementation of the Interaction Interface's Interact function, which handles what happens when a player interacts with this actor.
	/// </summary>
	/// <param name="InstigatorPawn"> The instigator of the interaction as a pawn</param>
	void TogglePickUpInteract_Implementation(APawn* InstigatorPawn) override;

	/// <summary>
	/// Returns if the plate is dirty or not
	/// </summary>
	/// <returns>
	/// True if dirty, false if not
	/// </returns>
	bool GetIsDirty() const;

	/// <summary>
	/// Sets whether the plate is dirty
	/// </summary>
	/// <param name="IsDirty">
	/// True if dirty, false if not
	/// </param>
	void SetIsDirty(bool IsDirty);

	/// <summary>
	/// Sets the plate material to a dynamic material so it can be highlighted
	/// </summary>
	void MakePlateMaterialDynamic();

	/// <summary>
	/// Highlights all the materials (That contain a HighlightColor param) of the Mesh
	/// </summary>
	virtual void HighlightFocusedActor_Implementation() override;

protected:

	/// <summary>
	/// The order the plate is holding, or null if the plate is holding no order
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeldOrder")
	ATripHoldableActor_Food* HeldFood = nullptr;

	// Stores whether the plate is dirty or not
	UPROPERTY(EditAnywhere)
	bool bIsDirty = false;
};
