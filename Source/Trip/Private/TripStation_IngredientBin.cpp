// Fill out your copyright notice in the Description page of Project Settings.


#include "TripStation_IngredientBin.h"
#include "TripCharacter.h"
#include "TripHoldableActor_Food.h"
#include "TripGameState_Level.h"
#include "TripActorPool.h"

void ATripStation_IngredientBin::InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorPlayer)
{
	if (LevelActorPool)
	{
		//Try to get a food actor from the current level's actor pool
		ATripHoldableActor_Food* IngredientActor = Cast<ATripHoldableActor_Food>(LevelActorPool->GetPooledActor(ATripHoldableActor_Food::StaticClass()));

		//If an actor was successfully gotten from the pool, initialize it with this bin's tags, update its mesh, and have the player pick it up 
		if (IngredientActor) 
		{
			IngredientActor->InitTagContainer(GrantedFoodTags);
			IngredientActor->UpdateActorState();

			InstigatorPlayer->PickUpActor(IngredientActor);
		}
	}
}
