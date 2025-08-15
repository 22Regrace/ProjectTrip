// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripHoldableActor.h"
#include "GameplayTagContainer.h"
#include "TripHoldableActor_Food.generated.h"

class UDataTable;

UCLASS(meta = (PrioritizeCategories = "OrderTags"))
class TRIP_API ATripHoldableActor_Food : public ATripHoldableActor
{
	GENERATED_BODY()

public:

	/// <summary>
	/// All the current gameplaytags that the Actor owns. These will be used for lookup when the Actor is updated.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OrderTags")
	TArray<FGameplayTagContainer> ActiveTagContainers = { };

	/// <summary>
	/// All the gameplaytags that cannot be combined with the current actor.
	/// </summary>
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "OrderTags")
	FGameplayTagContainer BlockedTags = FGameplayTagContainer::EmptyContainer;

	/// <summary>
	/// All the actions that a food can complete.
	/// </summary>
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "OrderTags")
	FGameplayTagContainer AllowedActionTags = FGameplayTagContainer::EmptyContainer;

	/// <summary>
	/// Updates all information of the current actor based upon the ActiveTagContainers. It looks up into the data table and updates the corresponding StaticMesh and BlockedTags for the Actor.
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void UpdateActorState();

	/// <summary>
	/// Attempts to combine this actor with another FoodActor update the other FoodActor
	/// </summary>
	/// <param name="CombineFoodActor"> The other FoodActor to combine this object with. </param>
	/// <returns> True if the two actors were successfully combined. False if actors were not combined. </returns>
	UFUNCTION(BlueprintCallable)
	bool CombineFoodItems(ATripHoldableActor_Food* CombineFoodActor);

	/// <summary>
	/// The implemementation of the Interaction Interface's Interact function, which handles what happens when a player interacts with this actor.
	/// </summary>
	/// <param name="InstigatorPawn"> The instigator of the interaction as a pawn</param>
	virtual void TogglePickUpInteract_Implementation(APawn* InstigatorPawn) override;

	/// <summary>
	/// Deletes the food actor stored on the plate and clears the plates reference
	/// </summary>
	virtual void DeleteFoodActor() override;

	/// <summary>
	/// Clears the current tag containers and initializes one new tag container.
	/// </summary>
	/// <param name="NewFoodTags"> The new tag container the actor should be set to. </param>
	void InitTagContainer(FGameplayTagContainer NewFoodTags);

	/// <summary>
	/// Removes all tags and all tag containers from the actor.
	/// </summary>
	void ClearTagContainers();

protected:

	/// <summary>
	/// Updates the Actor on spawn depending on inital gameplaytags.
	/// </summary>
	virtual void BeginPlay() override;

	/// <summary>
	/// Reads the data table of the holdable actors from the current level game state.
	/// </summary>
	void InitializeDataTable();

	/// <summary>
	/// The data table that contains all of the possible order variations for a food actor in a level.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UDataTable* FoodDataTable = nullptr;


};
