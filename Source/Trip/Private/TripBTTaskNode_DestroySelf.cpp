// Fill out your copyright notice in the Description page of Project Settings.


#include "TripBTTaskNode_DestroySelf.h"
#include "AIController.h"

EBTNodeResult::Type UTripBTTaskNode_DestroySelf::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    // Get the AI Controller and Controlled Pawn
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (AIController)
    {
        APawn* ControlledPawn = AIController->GetPawn();
        if (ControlledPawn)
        {
            // Destroy the pawn (despawn the AI character)
            ControlledPawn->Destroy();
            return EBTNodeResult::Succeeded;
        }
    }
    return EBTNodeResult::Failed;
}
