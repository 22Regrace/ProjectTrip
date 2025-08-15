// Fill out your copyright notice in the Description page of Project Settings.


#include "TripGameState_LevelTwo.h"
#include "TripAIController.h"
#include "TripAICharacter.h"
#include <Kismet/GameplayStatics.h>
#include "GameFramework/PlayerStart.h"

ATripGameState_LevelTwo::ATripGameState_LevelTwo()
{
	OnStationHasFoodTimerElapsed.AddDynamic(this, &ATripGameState_LevelTwo::HandleStationHasFoodTimerElapsed);
}

void ATripGameState_LevelTwo::HandleStationHasFoodTimerElapsed(ATripStation* AITargetStation)
{
    UE_LOG(LogTemp, Log, TEXT("Spawning an animal"));

    FVector Location = { -230, 170, 58 };
    ATripAICharacter* AICharacter =  GetWorld()->SpawnActor<ATripAICharacter>(AICharacterClass, Location, FRotator::ZeroRotator);
    
    if (AICharacter)
    {
        AICharacter->Initialize(AITargetStation);
        ATripAIController* AIController = GetWorld()->SpawnActor<ATripAIController>(AIControllerClass, Location, FRotator::ZeroRotator);
        if(AIController)
        {
            AIController->Possess(AICharacter);
        }
    }

    
}
