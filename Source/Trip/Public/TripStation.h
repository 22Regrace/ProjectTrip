// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TripInteractionInterface.h"
#include "TripStation.generated.h"

class ATripHoldableActor;
class ATripCharacter;
class UTripActorPool;
class ATripGameState_LevelTwo;

UCLASS(meta = (PrioritizeCategories = "Held Actor"))
class TRIP_API ATripStation : public AActor, public ITripInteractionInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATripStation();

protected:

	virtual void BeginPlay() override;

	/// <summary>
	/// Spawns a plate onto this Station.
	/// </summary>
	void SpawnPlate();

	/// <summary>
	/// Controls whether or not a plate should be spawned and attached to this Station, set in the BP of this class.
	/// </summary>
	UPROPERTY(EditInstanceOnly, Category = "Held Actor")
	bool bIsPlateSpawner = false;

	/// <summary>
	/// The static mesh of the plate that this Station spawns.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Held Actor")
	UStaticMesh* SpawnedPlateMesh = nullptr;

	/// <summary>
	/// The static mesh of the station.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* MeshComp = nullptr;

	/// <summary>
	/// The HoldableActor that is attached to this countertop, or null if nothing is attached.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Held Actor")
	ATripHoldableActor* AttachedActor = nullptr;

	UPROPERTY()
	FName PrimarySocketName = TEXT("CountertopSocket");

	/// <summary>
	/// The default response to a player without a held object interacting with a station without a held object.
	/// </summary>
	/// <param name="InstigatorPlayer"> The player interacting with the Station, as a TCharacter. </param>
	virtual void InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorPlayer);

	/// <summary>
	/// The default response to a player with a held object interacting with a station without a held object.
	/// </summary>
	/// <param name="InstigatorPlayer"> The player interacting with the Station, as a TCharacter. </param>
	virtual void InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer);

	/// <summary>
	/// The default response to a player without a held object interacting with a station with a held object.
	/// </summary>
	/// <param name="InstigatorPlayer"> The player interacting with the Station, as a TCharacter. </param>
	virtual void InteractStationFullHandsEmpty(ATripCharacter* InstigatorPlayer);

	/// <summary>
	/// The default response to a player with a held object interacting with a station with a held object.
	/// </summary>
	/// <param name="InstigatorPlayer"> The player interacting with the Station, as a TCharacter. </param>
	virtual void InteractStationFullHandsFull(ATripCharacter* InstigatorPlayer);

	/// <summary>
	/// Gets the actor pool which this bin should use from the current level's game state.
	/// </summary>
	void InitializeActorPool();

	/// <summary>
	/// The timer handle for how long an actor stays highlighted
	/// </summary>
	UPROPERTY()
	FTimerHandle TimerHandle_HighlightActorTimer;

	/// <summary>
	/// Holds all the dynamic materials that are highlighted when the actor is focused
	/// </summary>
	UPROPERTY()
	TArray<UMaterialInstanceDynamic*> DynamicMaterialArray = { };

	/// <summary>
	/// The actor pool which this ingredient bin should be creating items from.
	/// </summary>
	UPROPERTY()
	UTripActorPool* LevelActorPool = nullptr;

	

	UPROPERTY()
	ATripGameState_LevelTwo* LevelTwoGameState = nullptr;

public:	
	/// <summary>
	/// A timer that will start when food has been placed on the station, if the current gamestate is TripGameState_LevelTwo. Otherwise this will be unused.
	/// </summary>
	FTimerHandle TimerHandle_StationHasFood;

	/// <summary>
	/// Will trigger an event to that the GameState will spawn an animal to steal the food from this counter
	/// </summary>
	UFUNCTION()
	void StationHasFoodTimerElapsed();

	/// <summary>
	/// Gets the mesh component of this Station.
	/// </summary>
	/// <returns> The static mesh component of this. </returns>
	UStaticMeshComponent* GetMeshComp() const;

	/// <summary>
	/// Gets the name of the primary socket of this Station's mesh.
	/// </summary>
	/// <returns> The FName of this Station's primary socket. </returns>
	FName GetPrimarySocketName() const;

	/// <summary>
	/// The implemementation of the Interaction Interface's Interact function, which handles what occurs when a player interacts with this station.
	/// </summary>
	/// <param name="InstigatorPawn"> The instigator of the interaction as a pawn. </param>
	void TogglePickUpInteract_Implementation(APawn* InstigatorPawn);

	/// <summary>
	/// Highlights all the materials (That contain a HighlightColor param) of the Mesh
	/// </summary>
	virtual void HighlightFocusedActor_Implementation() override;

	/// <summary>
	/// Stops the highlights on the materials of the mesh
	/// </summary>
	virtual void StopHighlightFocusedActor_Implementation() override;

	/// <summary>
	/// Checks if the station has a currently attached actor.
	/// </summary>
	/// <returns> True if the station has an actor attached. </returns>
	UFUNCTION(BlueprintCallable)
	bool HasAttachedActor() const;

	/// <summary>
	/// Removes the reference to the currently attached actor.
	/// </summary>
	UFUNCTION(BlueprintCallable)
	virtual void RemoveAttachedActor();

	/// <summary>
	/// Sets an actor to be attached to the station.
	/// </summary>
	/// <param name="NewActor"> The HoldableActor to be attached to the station. </param>
	UFUNCTION(BlueprintCallable)
	virtual void SetAttachedActor(ATripHoldableActor* NewActor);

	/// <summary>
	/// Gets the actor attached to the station.
	/// </summary>
	/// <returns> The attached actor, or null if there is not one currently attached. </returns>
	UFUNCTION(BlueprintCallable)
	ATripHoldableActor* GetAttachedActor() const;

	/// <summary>
	/// The parameter name that is passed into the dynamic material highlight the material
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FName HighlightParamName = "HighlightColor";

	/// <summary>
	/// The highlight color when actor is focused
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FLinearColor HighlightColor = FLinearColor(1, 1, 0, 1);

};
