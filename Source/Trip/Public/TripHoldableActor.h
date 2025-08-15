// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TripInteractionInterface.h"
#include "TripHoldableActor.generated.h"

class UDataTable;
class UTripActorPool;

UCLASS()
class TRIP_API ATripHoldableActor : public AActor, public ITripInteractionInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATripHoldableActor();

	virtual void BeginPlay() override;

	/// <summary>
	/// Attaches this actor to a socket on an actor's component.
	/// </summary>
	/// <param name="AttachComp"> The component of the actor to attach this to. </param>
	/// <param name="SocketName"> The name of the socket on the AttachComp to attach this actor to. ("None" if unspecified) </param>
	UFUNCTION(BlueprintCallable)
	void AttachHeldActor(USceneComponent* AttachComp, FName SocketName);

	/// <summary>
	/// Detaches this actor from any others it is attached to.
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void DetachHeldActor();

	/// <summary>
	/// Default implementation of the interact system with NO LOGIC, will be overwritten in child classes
	/// </summary>
	/// <param name="InstigatorPawn"></param>
	virtual void TogglePickUpInteract_Implementation(APawn* InstigatorPawn);

	/// <summary>
	/// Highlights all the materials (That contain a HighlightColor param) of the Mesh
	/// </summary>
	virtual void HighlightFocusedActor_Implementation() override;

	/// <summary>
	/// Stops the highlights on the materials of the mesh
	/// </summary>
	virtual void StopHighlightFocusedActor_Implementation() override;

	/// <summary>
	/// Destroys the food actor on the plate or held in hand, NO LOGIC in HoldableActor, overwritten in child classes
	/// </summary>
	virtual void DeleteFoodActor();

	/// <summary>
	/// Sets the Actor Pool which this actor should return to when it is no longer in use.
	/// </summary>
	/// <param name="ActorPool"> The pool to return this actor to. </param>
	void SetReturnPool(UTripActorPool* ActorPool);

	/// <summary>
	/// Sets the mesh of this actor's mesh component.
	/// </summary>
	/// <param name="NewMesh"> The mesh to set this actor to. </param>
	void SetMesh(UStaticMesh* NewMesh);

	/// <summary>
	/// Gets the mesh component of this actor.
	/// </summary>
	/// <returns> The mesh component of this actor. </returns>
	UStaticMeshComponent* GetMeshComp() const;

	/// <summary>
	/// Sets the actor to be "dormant" when not in use or disables this dormancy
	/// </summary>
	/// <param name="bIsDormant"></param>
	void SetActorDormancy(bool bIsDormant);

protected:

	/// <summary>
	/// The Actor Pool which this actor should be returned to when it is no longer in use.
	/// </summary>
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Pooling")
	UTripActorPool* ReturnPool = nullptr;
	
	/// <summary>
	/// The static mesh of the holdable actor.
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp = nullptr;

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
	/// Makes the materials for the HoldableActor dynamic
	/// </summary>
	UFUNCTION()
	void CreateDynamicMaterials();

	/// <summary>
	/// The parameter name that is passed into the dynamic material highlight the material
	/// TODO: Currently, ActorPool prevents this from being set in blueprint.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FName HighlightParamName = "HighlightColor";

	/// <summary>
	/// The highlight color when actor is focused
	/// TODO: Currently, ActorPool prevents this from being set in blueprint. Defaults to yellow.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FLinearColor HighlightColor = FLinearColor(1, 1, 0, 1);
};