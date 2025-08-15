// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripHoldableActor_Plate.h"
#include "TripHoldableActor_Pot.generated.h"

#define INITIAL_INGREDIENT_INDEX 0

class UTripActionComponent;
class ATripStation_Burner;
class UWidgetComponent;

UCLASS()
class TRIP_API ATripHoldableActor_Pot : public ATripHoldableActor
{
	GENERATED_BODY()

public:

	ATripHoldableActor_Pot();

	void PostInitializeComponents();

	virtual void BeginPlay() override;

	/// <summary>
	/// Checks whether all conditions are met to allow the pot to start cooking
	/// </summary>
	/// <returns>
	/// True if cooking can start, false if not
	/// </returns>
	bool CanStartAction() const;

	/// <summary>
	/// Sets the burner pointer to which the pot is attached to
	/// </summary>
	/// <param name="Burner">
	/// Burner the pot is put down on
	/// </param>
	void SetAttachedBurner(ATripStation_Burner* Burner);

	/// <summary>
	/// Puts cooked food from a pot to a plate if possible
	/// </summary>
	/// <param name="CombinePlate">
	/// The plate that is being interacted with
	/// </param>
	void CombinePlate(ATripHoldableActor_Plate* CombinePlate);

	/// <summary>
	/// Updates the widget that shows how many ingredients are in the pot
	/// </summary>
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateNumFoodWidget();

	/// <summary>
	/// Clears the widget that shows how many ingredients are in the pot
	/// </summary>
	UFUNCTION(BlueprintImplementableEvent)
	void ClearNumFoodWidget();

	/// <summary>
	/// Changes the state of the food in the pot to cooked once the timer is over
	/// </summary>
	UFUNCTION()
	void OnActionCompleted();

	/// <summary>
	/// Checks to see if the current state of the food is cooked.
	/// </summary>
	/// <returns> true if food is cooked, false if food is not cooked or burnt </returns>
	UFUNCTION(BlueprintCallable)
	bool GetIsFoodCooked() const;

	/// <summary>
	/// Clears the HeldFood
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ClearHeldFood();

protected:

	/// <summary>
	/// The order the pot is holding, or null if the pot is holding no order
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeldOrder")
	ATripHoldableActor_Food* HeldFood = nullptr;

	/// <summary>
	/// The burner to which the pot is attached to, null if not on a burner
	/// </summary>
	UPROPERTY()
	ATripStation_Burner* AttachedBurner = nullptr;

	/// <summary>
	/// The action component of the pot
	/// </summary>
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UTripActionComponent> ActionComp = nullptr;

	/// <summary>
	/// Widget component of the pot that shows the amount of ingredients it has
	/// </summary>
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UWidgetComponent> NumFoodWidgetComp = nullptr;

	// The maximum number of ingredients the pot can hold
	UPROPERTY(BlueprintReadOnly)
	int32 MaxNumHeldFood = 3;

	// The number of ingredients currently in the pot
	UPROPERTY(BlueprintReadOnly)
	int32 NumHeldFood = 0;

	/// <summary>
	/// Sets food into the pot if possible
	/// </summary>
	/// <returns> 
	/// True if successfully set Actor, false if failed 
	/// </returns>
	bool SetFoodActor(ATripHoldableActor_Food* NewFoodActor);

	/// <summary>
	/// Destroys the FoodActor
	/// </summary>
	virtual void DeleteFoodActor() override;

	/// <summary>
	/// The override function for picking up/putting down the pot
	/// </summary>
	/// <param name="InstigatorPawn">
	/// The pawn that is initiating the interaction
	/// </param>
	virtual void TogglePickUpInteract_Implementation(APawn* InstigatorPawn) override;

	/// <summary>
	/// Highlights all the materials (That contain a HighlightColor param) of the Mesh
	/// </summary>
	virtual void HighlightFocusedActor_Implementation() override;

private:

	/// <summary>
	/// Sets the maximum number of ingredients the pot can hold, depending on the ingredient
	/// </summary>
	/// <param name="Max">
	/// What number to set the maximum to 
	/// </param>
	void SetMaxNumHeldFood(int32 Max);

	/// <summary>
	/// Checks whether the ingredient can be placed into the pot
	/// </summary>
	/// <param name="NewFoodActor">
	/// Ingredient trying to be added
	/// </param>
	/// <returns>
	/// Returns true if the ingredient can be set, false if not
	/// </returns>
	bool CheckCanFoodBeSet(ATripHoldableActor_Food* NewFoodActor);

	/// <summary>
	/// Checks whether the pot has hit its max for how much food it can hold
	/// </summary>
	/// <returns>
	/// Returns true if it is full, false if not
	/// </returns>
	bool CheckIsPotFull() const;
};
