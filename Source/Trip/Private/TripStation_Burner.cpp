// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation_Burner.h"
#include "TripActionComponent.h"
#include "TripHoldableActor_Pot.h"

void ATripStation_Burner::SetAttachedActor(ATripHoldableActor* NewActor)
{
	Super::SetAttachedActor(NewActor);

	ATripHoldableActor_Pot* Pot = Cast<ATripHoldableActor_Pot>(AttachedActor);
	if (Pot)
	{
		Pot->SetAttachedBurner(this);

		if (Pot->CanStartAction())
		{
			UTripActionComponent* Action = UTripActionComponent::GetAction(Pot);
			if (ensure(Action))
			{
				// Clears the widget showing how many ingredients are in the pot
				Pot->ClearNumFoodWidget();

				Action->StartAction();
			}
		}
	}
}

void ATripStation_Burner::RemoveAttachedActor()
{
	ATripHoldableActor_Pot* Pot = Cast<ATripHoldableActor_Pot>(AttachedActor);
	if (Pot)
	{
		Pot->SetAttachedBurner(nullptr);

		UTripActionComponent* Action = UTripActionComponent::GetAction(AttachedActor);
		if (Action && Action->GetIsActionRunning())
		{
			Action->PauseAction();
		}
	}

	Super::RemoveAttachedActor();
}