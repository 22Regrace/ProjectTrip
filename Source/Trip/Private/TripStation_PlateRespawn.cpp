// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation_PlateRespawn.h"
#include "TripGameState_Level.h"
#include "TripActorPool.h"
#include "TripHoldableActor_Plate.h"
#include "TripCharacter.h"

void ATripStation_PlateRespawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	//Bind the plate respawner to the plate respawning event of the game state
	ATripGameState_Level* GameState = Cast<ATripGameState_Level>(GetWorld()->GetGameState());
	if (GameState)
	{
		GameState->OnPlateRespawn.AddDynamic(this, &ATripStation_PlateRespawn::RespawnPlate);
	}
}

void ATripStation_PlateRespawn::InteractStationFullHandsEmpty(ATripCharacter* InstigatorCharacter)
{
	//If there is a plate to pick up, pop the most recent one off the stack and give it to the player
	if (PlateStack.Num() > 0)
	{
		InstigatorCharacter->PickUpActor(PlateStack.Pop());
	}
}

void ATripStation_PlateRespawn::InteractStationEmptyHandsFull(ATripCharacter* InstigatorCharacter)
{
	//Empty, as the player should not be able to place an item on this station
}

void ATripStation_PlateRespawn::RespawnPlate()
{
	if (LevelActorPool)
	{
		ATripHoldableActor_Plate* RespawnPlate = Cast<ATripHoldableActor_Plate>(LevelActorPool->GetPooledActor(ATripHoldableActor_Plate::StaticClass()));
		if (RespawnPlate)
		{
			//Once a plate has been gotten from the pool, add it to the stack and set it to be dirty if the bool is enabled
			PlateStack.Push(RespawnPlate);
			SetAttachedActor(RespawnPlate);
			RespawnPlate->SetIsDirty(bMakesPlatesDirty);

			if (bMakesPlatesDirty)
			{
				if (ensure(DirtyPlateMaterial))
				{
					RespawnPlate->GetMeshComp()->SetMaterial(0, DirtyPlateMaterial);
					RespawnPlate->MakePlateMaterialDynamic();
				}
			}
		}
		
		UE_LOG(LogTemp, Log, TEXT("Plate respawned. Array index: %d"), PlateStack.Num());
		//If this is the first plate on the stack, add it to the top of the counter
		if (PlateStack.Num() == 1)
		{
			RespawnPlate->AttachHeldActor(MeshComp, TEXT("CountertopSocket"));
		}

		//Otherwise, attach it to the plate below it on the stack
		else
		{
			if (PlateStack.IsValidIndex(PlateStack.Num() - 2))
			{
				ATripHoldableActor_Plate* TopPlate = PlateStack[PlateStack.Num() - 2];
				if (TopPlate)
				{
					RespawnPlate->AttachHeldActor(TopPlate->GetMeshComp(), TEXT("OnPlateSocket"));
				}
			}
		}
	}
}
