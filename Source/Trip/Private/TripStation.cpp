// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation.h"
#include "TripCharacter.h"
#include "TripActorPool.h"
#include "TripHoldableActor_Plate.h"
#include "TripGameState_Level.h"
#include "TripGameState_LevelTwo.h"
#include "TripHoldableActor_Food.h"
#include "Components/DecalComponent.h"
#include "Components/PrimitiveComponent.h"

// Sets default values
ATripStation::ATripStation()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
	MeshComp->SetupAttachment(RootComponent);

}

void ATripStation::BeginPlay()
{
	Super::BeginPlay();

	LevelTwoGameState = Cast<ATripGameState_LevelTwo>(GetWorld()->GetGameState());

	TArray<UMaterialInterface*> MaterialInterfaceArray = MeshComp->GetMaterials();

	for (int32 i = 0; i < MaterialInterfaceArray.Num(); i++)
	{
		if (ensure(MaterialInterfaceArray[i]))
		{
			if (!MaterialInterfaceArray[i]->IsA<UMaterialInstanceDynamic>())
			{
				DynamicMaterialArray.Add(UMaterialInstanceDynamic::Create(MaterialInterfaceArray[i], this));
				MeshComp->SetMaterial(i, DynamicMaterialArray[i]);
			}
			else
			{
				DynamicMaterialArray.Add(Cast<UMaterialInstanceDynamic>(MaterialInterfaceArray[i]));
				UE_LOG(LogTemp, Log, TEXT("Station already has a dynamic material"));
			}
		}
	}

	//Get the actor pool on the next tick, once the GameState has been initialized
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ATripStation::InitializeActorPool);
}

bool ATripStation::HasAttachedActor() const
{
	return !(AttachedActor == nullptr);
}

void ATripStation::SetAttachedActor(ATripHoldableActor* NewActor)
{
	if (NewActor)
	{
		NewActor->AttachHeldActor(GetRootComponent(), PrimarySocketName);

		AttachedActor = NewActor;

		if (LevelTwoGameState)
		{
			ATripHoldableActor_Food* FoodActor = Cast<ATripHoldableActor_Food>(AttachedActor);

			if (FoodActor)
			{
				GetWorld()->GetTimerManager().SetTimer(TimerHandle_StationHasFood, this, &ATripStation::StationHasFoodTimerElapsed, 2.5);
			}
		}
	}
}

ATripHoldableActor* ATripStation::GetAttachedActor() const
{
	return AttachedActor;
}

void ATripStation::RemoveAttachedActor()
{
	AttachedActor = nullptr;

	if (LevelTwoGameState)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_StationHasFood);
	}
}

void ATripStation::InitializeActorPool()
{
	ATripGameState_Level* CurrentGameState = Cast<ATripGameState_Level>(GetWorld()->GetGameState());

	if (ensure(CurrentGameState))
	{
		LevelActorPool = CurrentGameState->GetLevelActorPool();
	}

	//If this bool is true, this station should spawn a plate on startup
	if (LevelActorPool && bIsPlateSpawner)
	{
		SpawnPlate();
	}
}

void ATripStation::HighlightFocusedActor_Implementation()
{
	for (int32 i = 0; i < DynamicMaterialArray.Num(); i++)
	{
		if (DynamicMaterialArray[i])
		{
			DynamicMaterialArray[i]->UMaterialInstanceDynamic::SetVectorParameterValue(HighlightParamName, HighlightColor);
		}
	}

	if (AttachedActor)
	{
		if(AttachedActor->Implements<UTripInteractionInterface>())
		{
			//Highlights the HoldableActor on the counter
			ITripInteractionInterface::Execute_HighlightFocusedActor(AttachedActor);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(TimerHandle_HighlightActorTimer, this, &ATripStation::StopHighlightFocusedActor_Implementation, .05);
}

void ATripStation::StopHighlightFocusedActor_Implementation()
{
	for (int32 i = 0; i < DynamicMaterialArray.Num(); i++)
	{
		if (DynamicMaterialArray[i])
		{
			DynamicMaterialArray[i]->UMaterialInstanceDynamic::SetVectorParameterValue(HighlightParamName, FLinearColor(0, 0, 0, 0));
		}
	}

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_HighlightActorTimer);
}

void ATripStation::SpawnPlate()
{
	if (ensure(LevelActorPool))
	{
		//Get a plate from the actor pool and then set it as the attached actor of this station.
		ATripHoldableActor_Plate* SpawnedPlate = Cast<ATripHoldableActor_Plate>(LevelActorPool->GetPooledActor(ATripHoldableActor_Plate::StaticClass()));

		if (SpawnedPlate && ensure(SpawnedPlateMesh))
		{
			SpawnedPlate->SetMesh(SpawnedPlateMesh);
			SpawnedPlate->MakePlateMaterialDynamic();
			SetAttachedActor(SpawnedPlate);
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("A plate has failed to be spawned onto a countertop, likely because the pool of plates was empty."));
		}

	}
}

void ATripStation::InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorPlayer)
{
	//Default response is to not do anything when there is not an actor held by the player or the station
}

void ATripStation::InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer)
{
	//Attach the player's held actor to the countertop and remove it from the player
	if (InstigatorPlayer->IsHoldingActor())
	{

		SetAttachedActor(InstigatorPlayer->GetHeldActor());

		InstigatorPlayer->ClearPlayerHeldActor();
	}
}

void ATripStation::InteractStationFullHandsEmpty(ATripCharacter* InstigatorPlayer)
{
	//The player picks up the item from the counter and it is removed from the counter
	InstigatorPlayer->PickUpActor(AttachedActor);

	RemoveAttachedActor();
}

void ATripStation::InteractStationFullHandsFull(ATripCharacter* InstigatorPlayer)
{
	//Try to combine the items in the player's hand and attached to the station
	if (InstigatorPlayer->IsHoldingActor())
	{
		ATripHoldableActor* HoldableActor = Cast<ATripHoldableActor>(AttachedActor);
		if (ensure(HoldableActor))
		{
			HoldableActor->Execute_TogglePickUpInteract(HoldableActor, InstigatorPlayer);

		}
	}
}

void ATripStation::StationHasFoodTimerElapsed()
{
	//broadcast event to call AI
	if (LevelTwoGameState)
	{		
		LevelTwoGameState->OnStationHasFoodTimerElapsed.Broadcast(this);
	}
	
}

UStaticMeshComponent* ATripStation::GetMeshComp() const
{
	return MeshComp;
}

FName ATripStation::GetPrimarySocketName() const
{
	return PrimarySocketName;
}

void ATripStation::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
	ATripCharacter* InstigatorPlayer = Cast<ATripCharacter>(InstigatorPawn);
	if (ensure(InstigatorPlayer))
	{
		if (InstigatorPlayer->IsHoldingActor())
		{
			//If the player and the station both have items, the items will try to combine 
			if (HasAttachedActor())
			{
				InteractStationFullHandsFull(InstigatorPlayer);
			}

			//If the player has an item and the station does not, the player will place its item onto the counter
			else
			{
				InteractStationEmptyHandsFull(InstigatorPlayer);
			}
		}

		else
		{
			//If the player has no item and the station does, the player picks up the counter's item
			if (HasAttachedActor())
			{
				InteractStationFullHandsEmpty(InstigatorPlayer);
			}

			//Otherwise, there are no items to interact and nothing happens
			else
			{
				InteractStationEmptyHandsEmpty(InstigatorPlayer);
			}
		}
	}
}