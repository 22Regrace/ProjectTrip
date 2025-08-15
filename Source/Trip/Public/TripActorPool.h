// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "TripActorPool.generated.h"

class ATripHoldableActor_Food;
class ATripHoldableActor_Plate;
class ATripHoldableActor;
/**
 * 
 */
UCLASS(Blueprintable)
class TRIP_API UTripActorPool : public UObject
{
	GENERATED_BODY()

protected:

	/// <summary>
	/// The array which holds a pool of spawned food actors which can be used by other game objects to avoid spawning the food dynamically.
	/// </summary>
	UPROPERTY()
	TArray<ATripHoldableActor_Food*> FoodActorPool = { };

	/// <summary>
	/// The array which holds the pool of dynamically spawned plate actors.
	/// </summary>
	UPROPERTY()
	TArray<ATripHoldableActor_Plate*> PlateActorPool = { };

	/// <summary>
	/// The amount of food actors to store in the pool.
	/// </summary>
	UPROPERTY(EditAnywhere)
	int32 PooledFoodAmount = 40;

	/// <summary>
	/// The amount of plate actors to store in the pool.
	/// </summary>
	UPROPERTY(EditAnywhere)
	int32 PooledPlateAmount = 6;

public:

	/// <summary>
	/// Pops a food actor from the actor pool for use.
	/// </summary>
	/// <param name="ActorClass"> The HoldableActor subclass to gte a pooled actor of. Note this will only work with Plate and Food actors. </param>
	/// <returns> A Holdable Actor from the current pool, or nullptr if there are no actors left in the pool. </returns>
	ATripHoldableActor* GetPooledActor(const TSubclassOf<ATripHoldableActor>& ActorClass);

	/// <summary>
	/// Sets up the actor pool by spawning every actor in and setting them to be invisible.
	/// </summary>
	/// <param name="FoodAmount"> The amount of food actors to spawn, which serves. as the maximum capacity of this pool. </param>
	void InitializeActorPool();

	/// <summary>
	/// Returns an actor back to this pool for future use.
	/// </summary>
	/// <param name="ActorToPool"> The actor which is being returned. </param>
	void ReturnActorToPool(ATripHoldableActor* ActorToPool);
};
