// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation_TrashCan.h"
#include "TripCharacter.h"
#include "TripHoldableActor_Plate.h"
#include "TripHoldableActor_Food.h"

void ATripStation_TrashCan::InteractStationEmptyHandsFull(ATripCharacter* InstigatorPlayer)
{
	//Remove every food item tag from the actor the player is holding
	if (ensure(InstigatorPlayer) && InstigatorPlayer->IsHoldingActor())
	{
		//Deletion for HeldActor, if it is plate, will clear FoodActor off plate
		ATripHoldableActor* HeldActor = InstigatorPlayer->GetHeldActor();
		HeldActor->DeleteFoodActor();

	}
}
