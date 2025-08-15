// Fill out your copyright notice in the Description page of Project Settings.


#include "TripGameState_LevelThree.h"
#include "TripStation.h"
#include "Kismet/GameplayStatics.h"

void ATripGameState_LevelThree::BeginPlay()
{
	Super::BeginPlay();

	//Sets a repeating timer to swap the counters as soon as this level begins.
	GetWorldTimerManager().SetTimer(SwapTimerHandle, this, &ATripGameState_LevelThree::SwapCounters, TimeBetweenSwaps, true);
}

void ATripGameState_LevelThree::SwapCounters()
{
	//Swaps from an "easy mode" with only 1 counter swap to a "hard mode" with multiple swaps once a certain percentage of the level is complete
	int32 NumOfSwaps = (RemainingLevelTime >= (StartingLevelTime * DifficultyChangePercentComplete)) 
		? EasyModeSwapAmount : HardModeSwapAmount;

	for (int32 i = 0; i < NumOfSwaps; i++)
	{
		if (SwappableCounters.IsValidIndex(CounterPairIndex))
		{
			ATripStation* FirstCounter = SwappableCounters[CounterPairIndex].FirstStation;
			ATripStation* SecondCounter = SwappableCounters[CounterPairIndex].SecondStation;

			if (ensure(FirstCounter && SecondCounter))
			{
				//Get the location/rotation of both counters for the swap
				FVector FirstCounterLocation = FirstCounter->GetActorLocation();
				FRotator FirstCounterRotation = FirstCounter->GetActorRotation();
				FVector SecondCounterLocation = SecondCounter->GetActorLocation();
				FRotator SecondCounterRotation = SecondCounter->GetActorRotation();

				//Set the first counter to the second's location and rotation
				FirstCounter->SetActorLocationAndRotation(SecondCounterLocation, SecondCounterRotation);

				//Play the particle effect at the first counter
				if (FirstCounter->GetMeshComp())
				{
					if (FirstCounter->GetMeshComp()->DoesSocketExist(FirstCounter->GetPrimarySocketName()))
					{
						UGameplayStatics::SpawnEmitterAtLocation(this, SwapEffect,
							FirstCounter->GetMeshComp()->GetSocketLocation(FirstCounter->GetPrimarySocketName()), SecondCounterRotation);
					}
				}

				//Set the second counter to the first's location and rotation
				SecondCounter->SetActorLocationAndRotation(FirstCounterLocation, FirstCounterRotation);

				//Play the particle effect at the second counter
				if (SecondCounter->GetMeshComp())
				{
					if (SecondCounter->GetMeshComp()->DoesSocketExist(SecondCounter->GetPrimarySocketName()))
					{
						UGameplayStatics::SpawnEmitterAtLocation(this, SwapEffect,
							SecondCounter->GetMeshComp()->GetSocketLocation(SecondCounter->GetPrimarySocketName()), FirstCounterRotation);
					}
				}

				CounterPairIndex++;

				//If the index is out of the array's bounds, set it back to zero
				if (!SwappableCounters.IsValidIndex(CounterPairIndex))
				{
					CounterPairIndex = 0;
				}
			}
		}
	}
}
