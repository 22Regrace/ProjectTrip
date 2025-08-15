// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TripCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UTripInteractionComponent;
class ATripHoldableActor;

UCLASS()
class TRIP_API ATripCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATripCharacter();

protected:

	/// <summary>
	/// The actor the player is currently holding, or null if the player is not holding anything.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Held Object")
	ATripHoldableActor* HeldActor = nullptr;

	/// <summary>
	/// The component responsible for the character's enviornmnetal interactions.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UTripInteractionComponent* InteractComp;

	/// <summary>
	/// The input action for the player's movement.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Input_Move = NULL;

	/// <summary>
	/// The input action for the player's "interact" button, for picking up and putting down objects.
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* Input_TogglePickUpInteract = NULL;

	/// <summary>
	/// The input action for the player's "action" button, for starting actions at an action station
	/// </summary>
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* Input_ActionStationInteract = NULL;

	/// <summary>
	/// Executes the player's movement when the Input_Move action has been triggered.
	/// </summary>
	/// <param name="InputValue"></param>
	void Move(const FInputActionValue& InputValue);

	/// <summary>
	/// Executes an interaction when the Input_Interact input action has been triggered.
	/// </summary>
	/// <param name="InputValue"></param>
	void TogglePickUpInteract(const FInputActionValue& InputValue);

	/// <summary>
	/// Executes an interaction with an Action Station and starts the associated action if possible.
	/// </summary>
	/// <param name="InputValue"></param>
	void ActionStationInteract(const FInputActionValue& InputValue);

public:

	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/// <summary>
	/// Checks if the player is currently holding an object.
	/// </summary>
	/// <returns> True if the player is holding an actor. </returns>
	UFUNCTION(BlueprintCallable)
	bool IsHoldingActor() const;

	/// <summary>
	/// Getter for the currently held actor.
	/// </summary>
	/// <returns> The held actor, null if no actor is held. </returns>
	UFUNCTION(BlueprintCallable)
	ATripHoldableActor* GetHeldActor() const;

	/// <summary>
	/// Picks up an actor and attaches it to the character.
	/// </summary>
	/// <param name="ActorToHold"> The actor for the character to hold. </param>
	UFUNCTION(BlueprintCallable)
	void PickUpActor(ATripHoldableActor* ActorToHold);

	/// <summary>
	/// Detaches the currently held actor if there is one.
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void DropActor();

	/// <summary>
	/// Removes the reference to the currently held actor if there is one.
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ClearPlayerHeldActor();

	/// <summary>
	/// The distance behind the player to drop a held actor.
	/// </summary>
	UPROPERTY(EditAnywhere)
	float DropActorBehindDistance = 55.0f;
};
