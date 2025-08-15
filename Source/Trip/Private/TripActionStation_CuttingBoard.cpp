// Fill out your copyright notice in the Description page of Project Settings.


#include "TripActionStation_CuttingBoard.h"
#include "TripActionComponent.h"
#include "TripHoldableActor_Food.h"

ATripActionStation_CuttingBoard::ATripActionStation_CuttingBoard()
{
    ActionComp = CreateDefaultSubobject<UTripActionComponent>("ActionComp");
}

void ATripActionStation_CuttingBoard::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    ActionComp->OnActionCompleted.AddDynamic(this, &ATripActionStation_CuttingBoard::OnActionCompleted_Implementation);
}

bool ATripActionStation_CuttingBoard::CanActionStart_Implementation()
{
    if (ActionComp)
    {
        if (AttachedActor)
        {
            // Checks whether it is an ingredient on the station
            ATripHoldableActor_Food* AttachedFood = Cast<ATripHoldableActor_Food>(AttachedActor);
            if (AttachedFood)
            {
                // Checks whether it can be chopped or whether is has already been chopped
                if (AttachedFood->AllowedActionTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped"))))
                {
                    if (AttachedFood->ActiveTagContainers.Num() > 0 && !AttachedFood->ActiveTagContainers[0].HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped"))))
                    {
                        //when starting an action, clear the timer that will summon ai 
                        GetWorld()->GetTimerManager().ClearTimer(TimerHandle_StationHasFood);
                        return true;
                    }
                }
            }
        }
    }

	return false;
}

void ATripActionStation_CuttingBoard::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
    if (ActionComp)
    {
        // Lets the player pick up the ingredient if the action is not in progress
        if (!ActionComp->GetIsPaused() && !ActionComp->GetIsActionRunning())
        {
            Super::TogglePickUpInteract_Implementation(InstigatorPawn);
        }
    }
}

void ATripActionStation_CuttingBoard::OnActionCompleted_Implementation()
{
    // Changes the state of the actor attached to the station to chopped if possible 
    ATripHoldableActor_Food* AttachedFood = Cast<ATripHoldableActor_Food>(GetAttachedActor());
    if (AttachedFood)
    {
        AttachedFood->ActiveTagContainers[0].AddTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped")));
        AttachedFood->UpdateActorState();

        //When the action is finished, start the timer to summon ai
        GetWorld()->GetTimerManager().SetTimer(TimerHandle_StationHasFood, this, &ATripStation::StationHasFoodTimerElapsed, 2.5);
    }
}

ActionState ATripActionStation_CuttingBoard::GetActionState_Implementation() const
{
    if (ActionComp)
    {
        if (ActionComp->GetIsActionRunning())
        {
            // Returns that the player is currently chopping
            return CHOPPING;
        }
    }

    return NO_ACTION;
}

bool ATripActionStation_CuttingBoard::GetIsActionPaused_Implementation() const
{
    return ActionComp->GetIsPaused();
}
