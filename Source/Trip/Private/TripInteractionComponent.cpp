// Fill out your copyright notice in the Description page of Project Settings.


#include "TripInteractionComponent.h"
#include "TripInteractionInterface.h"
#include "TripCharacter.h"
#include "Components/CapsuleComponent.h"
#include "TripActionStationInterface.h"
#include "TripStation.h"
#include "TripActionComponent.h"

//Debug console command to turn on a drawing of when an interactable object is found (temporary until the interactable highlighting system is working).
static TAutoConsoleVariable<bool> CVarDebugDrawInteraction(TEXT("T.InteractionDebugDraw"), false, TEXT("Enable Debug Lines for Interaction Component."), ECVF_Cheat);

// Sets default values for this component's properties
UTripInteractionComponent::UTripInteractionComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

// Called every frame
void UTripInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//Will likely need to change this to move away from doing this every tick if it hurts performance
	FindBestInteractable();
}

void UTripInteractionComponent::TogglePickUpInteract()
{
	// Can't toggle pickup if player is completing an action
	if (CurrentActionStation == nullptr) 
	{
		if (FocusedActor) 
		{
			APawn* MyPawn = Cast<APawn>(GetOwner());

			//Execute an interaction with the focused actor if there is one
			if (MyPawn) 
			{
				ITripInteractionInterface::Execute_TogglePickUpInteract(FocusedActor, MyPawn);
			}
		}

		else 
		{
			ATripCharacter* OwningCharacter = Cast<ATripCharacter>(GetOwner());

			//If the character doesnt have an actor to focus on and is holding an item, drop that item
			if (OwningCharacter && OwningCharacter->IsHoldingActor()) 
			{
				OwningCharacter->DropActor();
			}
		}
	}
}

void UTripInteractionComponent::ActionStationInteract()
{
	// Executes an interaction with the focused actor if there is one
	if (FocusedActor)
	{
		// Checks whether an action station is already being interacted with
		if (CurrentActionStation == nullptr)
		{
			// Checks if the focused actor is a station
			ATripStation* Station = Cast<ATripStation>(FocusedActor);
			if (Station)
			{
				// Checks if the station implementents the Action Station Interface
				ITripActionStationInterface* ActionStation = Cast<ITripActionStationInterface>(Station);
				if (ActionStation)
				{
					if (ITripActionStationInterface::Execute_CanActionStart(Station))
					{
						UTripActionComponent* Action = UTripActionComponent::GetAction(Station);
						if (Action && !Action->GetIsActionRunning())
						{
							Action->StartAction();

							CurrentActionStation = Station;
						}
					}
				}
			}
		}
	}
}

void UTripInteractionComponent::FindBestInteractable()
{
	//Check the console variables to see if the interaction drawings are enabled
	bool bDebugDraw = CVarDebugDrawInteraction.GetValueOnGameThread();

	//This sweep only checks against the specified CollisionChannel
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(CollisionChannel);

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (OwnerCharacter == nullptr) 
	{
		return;
	}

	//Set the sweep to start 1/4 from the bottom of the owner's capsule component, and end directly in front of that in the direction the owner is facing
	UCapsuleComponent* OwnerCapsule = OwnerCharacter->GetCapsuleComponent();
	//float CapsuleLegOffset = (OwnerCapsule->GetScaledCapsuleHalfHeight());
	FVector SweepStart = OwnerCapsule->GetComponentLocation() - FVector(0.0f, 0.0f, OwnerCapsule->GetScaledCapsuleHalfHeight());
	FVector SweepEnd = SweepStart + (OwnerCharacter->GetActorForwardVector() * TraceDistance);

	TArray<FHitResult> Hits;

	FCollisionShape Shape;
	Shape.SetSphere(TraceRadius);

	//Start a sphrical sweep of the collision channel type from SweepStart to SweepEnd
	bool bBlockingHit = GetWorld()->SweepMultiByObjectType(Hits, SweepStart, SweepEnd, FQuat::Identity, ObjectQueryParams, Shape);

	FColor LineColor = bBlockingHit ? FColor::Green : FColor::Red;

	FocusedActor = nullptr;

	for (FHitResult& Hit : Hits) 
	{
		if (bDebugDraw) 
		{
			DrawDebugSphere(GetWorld(), Hit.ImpactPoint, TraceRadius, 32, LineColor, false, 2.0f);
		}

		//If an actor is found, it is set to the focused actor and the rest are ignored
		AActor* HitActor = Hit.GetActor();
		if (HitActor) 
		{
			FocusedActor = HitActor;
			break;
		}
	}

	UTripActionComponent* Action = UTripActionComponent::GetAction(CurrentActionStation);
	if (Action)
	{
		// If and action is running and the player is not longer focused on that action station, the action is paused
		if (CurrentActionStation != nullptr && FocusedActor != CurrentActionStation)
		{
			Action->PauseAction();

			//CurrentActionStation->PauseAction();
			CurrentActionStation = nullptr;
		}

		// Sets the current action station to null if the action is done
		if (!Action->GetIsActionRunning())
		{
			CurrentActionStation = nullptr;
		}
	}

	//Update this section with the functionality to highlight the outline of the focused actor
	if (FocusedActor) 
	{

	}
	else 
	{

	}

	//Draw a debug line of the sweep if necessary
	if (bDebugDraw) 
	{
		DrawDebugLine(GetWorld(), SweepStart, SweepEnd, LineColor, false, 2.0f, 0, 2.0f);
	}
}

TEnumAsByte<ActionState> UTripInteractionComponent::GetActionState() const
{
	// Checks whether the player is currently completing an action
	if (CurrentActionStation)
	{
		ITripActionStationInterface* ActionStation = Cast<ITripActionStationInterface>(CurrentActionStation);
		if (ActionStation)
		{
			// Returns the action that the player is currently doing
			return ITripActionStationInterface::Execute_GetActionState(CurrentActionStation);
		}
	}

	return NO_ACTION;
}