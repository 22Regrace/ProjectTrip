// Fill out your copyright notice in the Description page of Project Settings.


#include "TripAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"  
#include "TripAICharacter.h"
#include "TripStation.h"
#include "TripHoldableActor.h"

void ATripAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// Cast the possessed pawn to your specific character type
	ATripAICharacter* AICharacter = Cast<ATripAICharacter>(InPawn);
	if (AICharacter)
	{
		UE_LOG(LogTemp, Log, TEXT("Successfully possessed an ATripAICharacter: %s"), *AICharacter->GetName());

		if (ensureMsgf(BehaviorTree, TEXT("Behavior Tree is nullptr! Please assign BehaviorTree in your AI Controller."))) 
		{
			RunBehaviorTree(BehaviorTree);
		}

		GetBlackboardComponent()->SetValueAsVector("DespawnLocation", InPawn->GetActorLocation());
		if (AICharacter->TargetStation)
		{
			if (AICharacter->TargetStation->GetAttachedActor())
			{
				GetBlackboardComponent()->SetValueAsVector("MoveToLocation", AICharacter->TargetStation->GetAttachedActor()->GetActorLocation());
			}
		}
	}
}
