// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation_Submit.h"
#include "TripHoldableActor_Plate.h"
#include "TripGameState_Level.h"
#include "TripCharacter.h"

void ATripStation_Submit::InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer)
{
	if (InstigatorPlayer && InstigatorPlayer->IsHoldingActor())
	{
		ATripHoldableActor* SubmitActor = InstigatorPlayer->GetHeldActor();

		ATripGameState_Level* CurrentGameState = Cast<ATripGameState_Level>(GetWorld()->GetGameState());

		if (CurrentGameState)
		{
			ATripHoldableActor_Plate* SubmitPlate = Cast<ATripHoldableActor_Plate>(SubmitActor);

			//Only check the order and delete it if it is a plate containing food
			if (SubmitPlate)
			{
				CurrentGameState->CheckOrder(SubmitPlate);
				SubmitPlate->DeleteFoodActor();
				SubmitPlate->DeletePlateActor();
				InstigatorPlayer->ClearPlayerHeldActor();
			}
		}

		
	}
}
