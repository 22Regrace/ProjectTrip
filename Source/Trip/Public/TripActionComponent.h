// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TripActionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnActionCompleted);

class UTripAction;
class UTripActionProgressWidget;

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TRIP_API UTripActionComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UTripAction> Action = nullptr;

	// Handle for calling the UpdateAction function when looping
	FTimerHandle UpdateActionHandle;

	// The rate at which the UpdateAction function will be called when the timer is active
	UPROPERTY()
	float UpdateActionRate = 0.01;

	/// <summary>
	/// The function to broadcast when the action has completed
	/// </summary>
	UFUNCTION(NetMulticast, Reliable)
	void MulticastActionCompleted();

public:

	UTripActionComponent();

	/// <summary>
	/// The tick for action component to update the action when it is running
	/// </summary>
	/// <param name="DeltaTime"></param>
	/// <param name="TickType"></param>
	/// <param name="ThisTickFunction"></param>
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/// <summary>
	/// Starts the action associated with this actor and sets a timer for the UpdateAction function to start looping. Sets the action pointer if not created yet
	/// </summary>
	UFUNCTION(BlueprintNativeEvent)
	void StartAction();

	/// <summary>
	/// Pauses the action's progress
	/// </summary>
	UFUNCTION(BlueprintNativeEvent)
	void PauseAction();

	/// <summary>
	/// Stops the UpdateAction function and, if the action is completed, calls the Multicast to broadcast that the action is over
	/// </summary>
	/// <param name="bIsComplete"> If the action is complete and this "stop" should multicast out that the action is over. </param>
	UFUNCTION(BlueprintNativeEvent)
	void StopAction(bool bIsComplete);


	/// <summary>
	/// Gets if the action is currently running
	/// </summary>
	/// <returns>
	/// Returns true if the action is running, returns false if not
	/// </returns>
	UFUNCTION()
	bool GetIsActionRunning() const;

	/// <summary>
	/// Returns whether the action is currently paused
	/// </summary>
	/// <returns>
	/// True if paused, false if not
	/// </returns>
	UFUNCTION()
	bool GetIsPaused() const;

	/// <summary>
	/// Returns the action pointer of the actor passed in
	/// </summary>
	/// <param name="FromActor">
	/// The actor in which you are retrieving the action from
	/// </param>
	/// <returns>
	/// Returns the action pointer
	/// </returns>
	static UTripActionComponent* GetAction(AActor* FromActor);

	/// <summary>
	/// Event to broadcast when the action has completed
	/// </summary>
	UPROPERTY(BlueprintAssignable)
	FOnActionCompleted OnActionCompleted;
};
