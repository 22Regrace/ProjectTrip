// Fill out your copyright notice in the Description page of Project Settings.


#include "TripBTTaskNode_EatFood.h"
#include "AIController.h"
#include "TripStation.h"
#include "TripActionStationInterface.h"
#include "TripHoldableActor_Food.h"
#include "TripAICharacter.h"

EBTNodeResult::Type UTripBTTaskNode_EatFood::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    // Get the AI Controller and Controlled Pawn
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (AIController)
    {
        ATripAICharacter* AICharacter = Cast<ATripAICharacter>(AIController->GetPawn());
        if (AICharacter)
        {
            ATripStation* TargetStation = Cast<ATripStation>(AICharacter->TargetStation);
            if(TargetStation)
            {
                // Check whether it is an action station that started and paused once the AI was already on the path
                // Abort if so
                ITripActionStationInterface* ActionStation = Cast<ITripActionStationInterface>(TargetStation);
                if (ActionStation && ITripActionStationInterface::Execute_GetIsActionPaused(TargetStation))
                {
                    return EBTNodeResult::Failed;
                }

                ATripHoldableActor_Food* Food = Cast<ATripHoldableActor_Food>(TargetStation->GetAttachedActor());
                if (Food)
                {
                    Food->DeleteFoodActor();
                    TargetStation->RemoveAttachedActor();

                    return EBTNodeResult::Succeeded;
                }
            }
        }
    }
    return EBTNodeResult::Failed;
}
