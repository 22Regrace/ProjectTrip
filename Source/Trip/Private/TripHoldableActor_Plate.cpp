// Fill out your copyright notice in the Description page of Project Settings.


#include "TripHoldableActor_Plate.h"
#include "TripHoldableActor_Food.h"
#include "TripHoldableActor_Pot.h"
#include "TripCharacter.h"
#include "TripStation.h"
#include "TripActorPool.h"

ATripHoldableActor_Plate::ATripHoldableActor_Plate()
{
	MeshComp->BodyInstance.bOverrideMass = true;
	MeshComp->BodyInstance.SetMassOverride(100000.0f);
}

bool ATripHoldableActor_Plate::SetFoodActor(ATripHoldableActor_Food* NewFoodActor)
{
	if(ensure(NewFoodActor)) {
		
		ATripCharacter* OwningCharacter = Cast<ATripCharacter>(NewFoodActor->GetAttachParentActor());

		//If no food is on the plate and plate is clean
		if (HeldFood == nullptr && !bIsDirty)
		{
			//If food has any status tag (Chopped, Cooked), meaning ingredient is not raw
			if (NewFoodActor->ActiveTagContainers[0].HasTag(FGameplayTag::RequestGameplayTag(FName("Status"))))
			{
				if (OwningCharacter)
				{
					NewFoodActor->DetachHeldActor();
					OwningCharacter->ClearPlayerHeldActor();
				}
				HeldFood = NewFoodActor;
				HeldFood->AttachHeldActor(MeshComp, TEXT("OnPlateSocket"));
				return true;
			}
		}
		else
		{
			//TODO combine items logic that hold another item to cut down on casts.
			//Only disconnects the player's held actor if the combine is successful
			if (OwningCharacter && HeldFood->CombineFoodItems(NewFoodActor))
			{
				NewFoodActor->DetachHeldActor();
				OwningCharacter->ClearPlayerHeldActor();
				return true;
			}

			ATripStation* OwningStation = Cast<ATripStation>(NewFoodActor->GetAttachParentActor());

			//Checks if the owner of the food is a station, disconnects the food from the station of the combine is successful
			if (OwningStation && HeldFood->CombineFoodItems(NewFoodActor))
			{
				NewFoodActor->DetachHeldActor();
				OwningStation->RemoveAttachedActor();
				return true;
			}

			ATripHoldableActor_Pot* OwningPot = Cast<ATripHoldableActor_Pot>(NewFoodActor->GetAttachParentActor());

			//Checks if the owner of the food is a pot and clears food from pot if combining food is a success
			if (OwningPot && HeldFood->CombineFoodItems(NewFoodActor))
			{
				NewFoodActor->DetachHeldActor();
				OwningPot->ClearHeldFood();
				return true;
			}
		}

	}
	return false;
}

bool ATripHoldableActor_Plate::PlateHasFood()
{
	//If HeldFood is not null then the plate has food
	return HeldFood != nullptr;
}

void ATripHoldableActor_Plate::ClearHeldFood()
{
	HeldFood->DetachHeldActor();
	HeldFood = nullptr;
	return;
}

void ATripHoldableActor_Plate::DeleteFoodActor()
{
	if (HeldFood)
	{
		HeldFood->DetachHeldActor();
		HeldFood->DeleteFoodActor();
		HeldFood = nullptr;
	}

	return;
}

void ATripHoldableActor_Plate::DeletePlateActor()
{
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

bool ATripHoldableActor_Plate::CombinePlates(ATripHoldableActor_Plate* CombinePlate)
{
	if (HeldFood->CombineFoodItems(Cast<ATripHoldableActor_Food>(CombinePlate->GetFoodActor())))
	{
		UE_LOG(LogTemp, Log, TEXT("Plates Combined"));
		return true;
	}
	else
	{
		//If either plate does not have food then plates swap
		if (!PlateHasFood() ^ !CombinePlate->PlateHasFood())
		{
			UE_LOG(LogTemp, Log, TEXT("Plates Swapped"));
			ATripCharacter* OwningCharacter = Cast<ATripCharacter>(CombinePlate->GetAttachParentActor());
			OwningCharacter->DropActor();

			ATripStation* OwningStation = Cast<ATripStation>(GetAttachParentActor());
			if (OwningStation)
			{
				OwningStation->SetAttachedActor(CombinePlate);
			}
			else
			{
				CombinePlate->SetActorLocation(GetActorLocation());
			}

			OwningCharacter->PickUpActor(this);
		}
		
	}
	return false;
}

void ATripHoldableActor_Plate::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
	ATripCharacter* InstigatorPlayer = Cast<ATripCharacter>(InstigatorPawn);
	if (ensure(InstigatorPlayer))
	{
		//If the player is holding an actor, attempt to combine the two
		if (InstigatorPlayer->IsHoldingActor())
		{
			if (!bIsDirty)
			{
				//If plate, combine the FoodActors on the plates
				ATripHoldableActor_Plate* PlateActor = Cast<ATripHoldableActor_Plate>(InstigatorPlayer->GetHeldActor());
				if (PlateActor)
				{
					CombinePlates(PlateActor);
				}
				else
				{
					// If the playre is holding a pot, try to put the pot ingredients on the plate
					ATripHoldableActor_Pot* PotActor = Cast<ATripHoldableActor_Pot>(InstigatorPlayer->GetHeldActor());
					if (PotActor)
					{
						PotActor->CombinePlate(this);
					}
					else 
					{
						// Puts food on plate
						SetFoodActor(Cast<ATripHoldableActor_Food>(InstigatorPlayer->GetHeldActor()));
					}
				
				}
			}
		}
		//If not, the player should pick up this actor
		else
		{
			InstigatorPlayer->PickUpActor(this);
		}
	}
}

bool ATripHoldableActor_Plate::GetIsDirty() const
{
	return bIsDirty;
}

void ATripHoldableActor_Plate::SetIsDirty(bool IsDirty)
{
	bIsDirty = IsDirty;
}

void ATripHoldableActor_Plate::MakePlateMaterialDynamic()
{
	//TODO make plate spawn and plate state change happen within plate
	CreateDynamicMaterials();
}

void ATripHoldableActor_Plate::HighlightFocusedActor_Implementation()
{
	//Highlights the plate
	Super::HighlightFocusedActor_Implementation();

	//Highlights the held food (if possible)
	if (HeldFood)
	{
		ITripInteractionInterface::Execute_HighlightFocusedActor(HeldFood);
	}
}

ATripHoldableActor* ATripHoldableActor_Plate::GetFoodActor() const
{
	return HeldFood;
}