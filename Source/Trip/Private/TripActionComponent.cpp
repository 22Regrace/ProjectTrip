// Fill out your copyright notice in the Description page of Project Settings.


#include "TripActionComponent.h"
#include "TripAction.h"

UTripActionComponent::UTripActionComponent()
{    
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
}

// Called when the game starts
void UTripActionComponent::BeginPlay()
{
	Super::BeginPlay();

    // Initializes the action pointer
    UTripAction* NewAction = NewObject<UTripAction>(GetOwner());
    if (ensure(NewAction))
    {
        Action = NewAction;
    }
}

void UTripActionComponent::StartAction_Implementation()
{
    if (ensure(Action) && !GetIsActionRunning())
    {
        Action->StartAction();

        // Start calling the tick function to update the action
        SetComponentTickEnabled(true);
    }
}

void UTripActionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (ensure(Action))
    {
        // Stops the action once it is over
        if (Action->UpdateAction(DeltaTime))
        {
            StopAction(true);
        }
    }
}

void UTripActionComponent::PauseAction_Implementation()
{
    if (ensure(Action))
    {
        Action->PauseAction();
    }

    // Stops updating the action
    SetComponentTickEnabled(false);
}

void UTripActionComponent::StopAction_Implementation(bool bIsComplete)
{
    SetComponentTickEnabled(false);

    if (Action)
    {
        Action->StopAction();
    }

    //Only send out this event if the action is set to be completed
    if (bIsComplete)
    {
        MulticastActionCompleted();
    }
}

bool UTripActionComponent::GetIsActionRunning() const
{
    if (ensure(Action))
    {
        if (Action->GetIsActionRunning())
        {
            return true;
        }
    }

    return false;
}

bool UTripActionComponent::GetIsPaused() const
{
    return Action->GetIsPaused();
}

UTripActionComponent* UTripActionComponent::GetAction(AActor* FromActor)
{
    // Returns the action pointer of the passed in actor
    if (FromActor)
    {
        return FromActor->FindComponentByClass<UTripActionComponent>();
    }

    return nullptr;
}

void UTripActionComponent::MulticastActionCompleted_Implementation()
{
    // Broadcasts that the action is over to all those who are binded to the function
    OnActionCompleted.Broadcast();
}