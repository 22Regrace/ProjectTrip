// Fill out your copyright notice in the Description page of Project Settings.

#include "TripHoldableActor_Food.h"
#include "Engine/DataTable.h"
#include "TripFoodData.h"
#include "TripGameModeBase.h"
#include "TripHoldableActor_Plate.h"
#include "TripCharacter.h"
#include "TripActorPool.h"
#include "TripGameState_Level.h"
#include "TripStation.h"

void ATripHoldableActor_Food::BeginPlay()
{
	Super::BeginPlay();

	//Get the mesh data table on the next tick, once the GameState has been initialized
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ATripHoldableActor_Food::InitializeDataTable);
}

void ATripHoldableActor_Food::InitializeDataTable()
{
	ATripGameState_Level* CurrentGameState = Cast<ATripGameState_Level>(GetWorld()->GetGameState());
	if (ensure(CurrentGameState))
	{
		FoodDataTable = CurrentGameState->GetFoodDataTable();
	}
}

void ATripHoldableActor_Food::DeleteFoodActor()
{
	UE_LOG(LogTemp, Warning, TEXT("Actor Deleted"));

	ATripCharacter* OwningCharacter = Cast<ATripCharacter>(GetAttachParentActor());
	if (OwningCharacter)
	{
		OwningCharacter->ClearPlayerHeldActor();
	}

	ATripHoldableActor_Plate* OwningPlate = Cast<ATripHoldableActor_Plate>(GetAttachParentActor());
	if (OwningPlate)
	{
		OwningPlate->ClearHeldFood();
	}

	//If it has a pool to return to, return it to that pool
	if (ReturnPool)
	{
		ReturnPool->ReturnActorToPool(this);
	}

	//If not, destroy it but log as a warning
	else
	{
		Destroy();
		UE_LOG(LogTemp, Warning, TEXT("WARNING: An Actor was deleted that did not have a proper Actor Pool to return to."));
	}
}

void ATripHoldableActor_Food::InitTagContainer(FGameplayTagContainer NewFoodTags)
{
	ClearTagContainers();

	ActiveTagContainers.Add(NewFoodTags);
}

void ATripHoldableActor_Food::ClearTagContainers()
{
	//If there are containers to delete, delete them and empty the container array
	for (FGameplayTagContainer FoodTags : ActiveTagContainers)
	{
		FoodTags.Reset();
	}
	ActiveTagContainers.Empty();
}

bool ATripHoldableActor_Food::CombineFoodItems(ATripHoldableActor_Food* CombineFoodActor)
{
	TArray<FGameplayTagContainer>& CombineActorContainers = CombineFoodActor->ActiveTagContainers;

	//If either plate does not have food, no combination logic is needed
	if (this == nullptr || CombineFoodActor == nullptr)
	{
		return false;
	}

	//If either ingredient has no status (Raw ingredient), no combination logic is needed
	if (!ActiveTagContainers[0].HasTag(FGameplayTag::RequestGameplayTag(FName("Status"))) || !CombineActorContainers[0].HasTag(FGameplayTag::RequestGameplayTag(FName("Status"))))
	{
		return false;
	}

	//Checks if the combining actor has any blocked tags
	for (const FGameplayTagContainer& CombineActorCurrentTag : CombineActorContainers)
	{
		if (CombineActorCurrentTag.HasAny(BlockedTags))
		{
			UE_LOG(LogTemp, Warning, TEXT("Actor has blocked tag, combining failed."));

			return false;
		}
	}

	TArray<FGameplayTagContainer> SharedContainersArray = {};
	for (const FGameplayTagContainer& CombineActorCurrentContainer : CombineActorContainers)
	{
		if (!ActiveTagContainers.Contains(CombineActorCurrentContainer))
		{
			ActiveTagContainers.Add(CombineActorCurrentContainer);
		}
		else
		{
			SharedContainersArray.Add(CombineActorCurrentContainer);
		}
	}

	CombineActorContainers = SharedContainersArray;

	UpdateActorState();

	//Update the combined actor's tags and update it as well
	CombineFoodActor->ActiveTagContainers = CombineActorContainers;
	CombineFoodActor->UpdateActorState();

	UE_LOG(LogTemp, Warning, TEXT("Items Successfully Combined"));
	return true;
}

void ATripHoldableActor_Food::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
	//TODO: Make the parameter ATripCharacter and not APawn, it is used as ATripCharacter everywhere
	ATripCharacter* InstigatorPlayer = Cast<ATripCharacter>(InstigatorPawn);
	if (ensure(InstigatorPlayer))
	{
		bool bIsAttachedStation = false;
		ATripStation* OwningStation = Cast<ATripStation>(GetAttachParentActor());
		if (OwningStation)
		{
			bIsAttachedStation = true;
		}

		//If the player is not holding an actor, pick up this actor
		if (InstigatorPlayer->IsHoldingActor())
		{
			//If player is holding a plate
			ATripHoldableActor_Plate* PlateActor = Cast<ATripHoldableActor_Plate>(InstigatorPlayer->GetHeldActor());
			if (PlateActor)
			{
				//Attach FoodActor to held plate and puts plated food on station if applicable
				if (PlateActor->SetFoodActor(this))
				{
					if (bIsAttachedStation && OwningStation)
					{
						InstigatorPlayer->DropActor();
						OwningStation->SetAttachedActor(PlateActor);
					}
				}

			}
		}
		else
		{
			InstigatorPlayer->PickUpActor(this);
		}
	}
}

void ATripHoldableActor_Food::UpdateActorState()
{
	//If actor has no remaining gameplaytag containers, destroy it and remove it from its owner
	if (ActiveTagContainers.Num() == 0)
	{
		DeleteFoodActor();
		return;
	}

	if (!ensure(FoodDataTable))
	{
		UE_LOG(LogTemp, Warning, TEXT("No table was set for this actor"));
		return;
	}

	TArray<FName> RowNames = FoodDataTable->GetRowNames();

	for (const FName& CurrentRow : RowNames)
	{
		FFoodTableRow* CurrentRowInfo = FoodDataTable->FindRow<FFoodTableRow>(CurrentRow, TEXT(""));
		if (ensure(CurrentRowInfo))
		{
			UTripFoodData* CurrentFoodData = CurrentRowInfo->FoodActorData;
			if (ensure(CurrentFoodData))
			{
				TArray<FGameplayTagContainer>& FoodActorContainers = CurrentFoodData->ActiveTagContainers;

				if (ActiveTagContainers.Num() != FoodActorContainers.Num())
				{
					//If current actor's data in table doesn't have same amount of containers as the updating FoodActor
					continue;
				}

				//This is true if every container of the current actor matches every container of some FoodData in the table
				bool bHasAllMatchingTags = true;

				for (const FGameplayTagContainer& CurrentTagContainer : ActiveTagContainers)
				{
					//Is the current tag matching
					bool bHasMatchingTag = false;

					for (const FGameplayTagContainer& CurrentFoodActorContainer : FoodActorContainers)
					{

						bHasMatchingTag = CurrentFoodActorContainer.HasAllExact(CurrentTagContainer);

						//If any tags are matching with given index
						if (bHasMatchingTag)
						{
							break;
						}

					}

					if (!bHasMatchingTag)
					{
						bHasAllMatchingTags = false;
					}
				}

				if (bHasAllMatchingTags)
				{
					UStaticMesh* NewMesh = CurrentFoodData->FoodMesh;
					TArray<UMaterial*> NewMaterials = CurrentFoodData->FoodMaterials;
					if (ensure(NewMesh))
					{
						//Sets the new data for the HoldableActor
						BlockedTags = CurrentFoodData->BlockedTags;
						AllowedActionTags = CurrentFoodData->AllowedActionTags;
						MeshComp->SetStaticMesh(NewMesh);
						//Updates the mesh with the new materials
						if (ensure(!NewMaterials.IsEmpty()))
						{
							for (int32 i = 0; i < NewMaterials.Num(); i++)
							{
								MeshComp->SetMaterial(i, NewMaterials[i]);
							}
						}
						//Makes materials of the new mesh dynamic
						CreateDynamicMaterials();
						return;
					}

				}

			}

		}
	}
}
