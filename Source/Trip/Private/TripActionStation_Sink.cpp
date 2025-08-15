// Fill out your copyright notice in the Description page of Project Settings.


#include "TripActionStation_Sink.h"
#include "TripActionComponent.h"
#include "TripHoldableActor_Plate.h"
#include "TripCharacter.h"

ATripActionStation_Sink::ATripActionStation_Sink()
{
	ActionComp = CreateDefaultSubobject<UTripActionComponent>("ActionComp");

	PrimarySocketName = TEXT("SinkSocket");
}

void ATripActionStation_Sink::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	ActionComp->OnActionCompleted.AddDynamic(this, &ATripActionStation_Sink::OnActionCompleted_Implementation);
}

bool ATripActionStation_Sink::CanActionStart_Implementation()
{
	if (ActionComp)
	{
		if (AttachedActor)
		{
			ATripHoldableActor_Plate* Plate = Cast<ATripHoldableActor_Plate>(AttachedActor);
			if (Plate)
			{
				if (Plate->GetIsDirty())
				{
					return true;
				}
				else
				{
					UE_LOG(LogTemp, Log, TEXT("Plate is already clean"));
				}
			}
		}
	}

	return false;
}

void ATripActionStation_Sink::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
	//If there is a plate on the plate stack which can be picked up, it should always be picked up
	ATripCharacter* InstigatorCharacter = Cast<ATripCharacter>(InstigatorPawn);
	if (InstigatorCharacter)
	{
		if (PlateStack.Num() > 0 && !InstigatorCharacter->IsHoldingActor())
		{
			InstigatorCharacter->PickUpActor(PlateStack.Pop());
		}
	}

	if (ActionComp)
	{
		// Lets the player pick up the ingredient if the action is not in progress
		if (!ActionComp->GetIsPaused() && !ActionComp->GetIsActionRunning())
		{
			Super::TogglePickUpInteract_Implementation(InstigatorPawn);
		}
	}
}

void ATripActionStation_Sink::InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorCharacter)
{
	//If there is a plate to pick up, pop the most recent one off the stack and give it to the player
	if (PlateStack.Num() > 0)
	{
		InstigatorCharacter->PickUpActor(PlateStack.Pop());
	}
}

void ATripActionStation_Sink::InteractStationEmptyHandsFull(ATripCharacter* InstigatorCharacter)
{
	ATripHoldableActor_Plate* HeldPlate = Cast<ATripHoldableActor_Plate>(InstigatorCharacter->GetHeldActor());
	if (HeldPlate)
	{
		if (HeldPlate->GetIsDirty())
		{
			Super::InteractStationEmptyHandsFull(InstigatorCharacter);
		}
	}
}

void ATripActionStation_Sink::OnActionCompleted_Implementation()
{
	// Changes the state of the plate to clean
	ATripHoldableActor_Plate* Plate = Cast<ATripHoldableActor_Plate>(AttachedActor);
	if (Plate)
	{
		Plate->SetIsDirty(false);

		if (ensure(CleanPlateMaterial))
		{
			Plate->GetMeshComp()->SetMaterial(0, CleanPlateMaterial);
			Plate->MakePlateMaterialDynamic();
		}

		UE_LOG(LogTemp, Log, TEXT("Plate cleaned!"));

		PlateStack.Push(Plate);

		RemoveAttachedActor();

		//If this is the first plate on the stack, add it to the top of the counter
		if (PlateStack.Num() == 1)
		{
			Plate->AttachHeldActor(MeshComp, TEXT("CountertopSocket"));
		}

		//Otherwise, attach it to the plate below it on the stack
		else
		{
			if (PlateStack.IsValidIndex(PlateStack.Num() - 2))
			{
				ATripHoldableActor_Plate* TopPlate = PlateStack[PlateStack.Num() - 2];
				if (TopPlate)
				{
					Plate->AttachHeldActor(TopPlate->GetMeshComp(), TEXT("OnPlateSocket"));
				}
			}
		}
	}
}

ActionState ATripActionStation_Sink::GetActionState_Implementation() const
{
	if (ActionComp)
	{
		if (ActionComp->GetIsActionRunning())
		{
			// Returns that the player is currently washing dishes
			return WASHING_DISHES;
		}
	}

	return NO_ACTION;
}

bool ATripActionStation_Sink::GetIsActionPaused_Implementation() const
{
	return ActionComp->GetIsPaused();
}
