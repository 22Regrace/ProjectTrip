// Fill out your copyright notice in the Description page of Project Settings.


#include "TripActorPool.h"
#include "TripHoldableActor_Food.h"
#include "TripHoldableActor_Plate.h"

void UTripActorPool::InitializeActorPool()
{
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    //Spawn in every food actor at once
	for (int32 CurrentFoodItem = 0; CurrentFoodItem < PooledFoodAmount; CurrentFoodItem++)
	{
        ATripHoldableActor_Food* NewFoodActor = GetWorld()->SpawnActor<ATripHoldableActor_Food>
            (ATripHoldableActor_Food::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

        if (ensure(NewFoodActor)) 
        {
            //Set the actor to return to this pool, and make it invisible and unusable for the game world.
            NewFoodActor->SetReturnPool(this);
            NewFoodActor->SetActorDormancy(true);
            FoodActorPool.Add(NewFoodActor);
        }
	}

    //Spawn in every plate actor at once
    for (int32 CurrentPlateItem = 0; CurrentPlateItem < PooledPlateAmount; CurrentPlateItem++)
    {
        ATripHoldableActor_Plate* NewPlateActor = GetWorld()->SpawnActor<ATripHoldableActor_Plate>
            (ATripHoldableActor_Plate::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

        if (ensure(NewPlateActor))
        {
            //Set the actor to return to this pool, and make it invisible and unusable for the game world.
            NewPlateActor->SetReturnPool(this);
            NewPlateActor->SetActorDormancy(true);
            PlateActorPool.Add(NewPlateActor);
        }
    }
}

ATripHoldableActor* UTripActorPool::GetPooledActor(const TSubclassOf<ATripHoldableActor>& ActorClass)
{
    if (ActorClass->IsChildOf(ATripHoldableActor_Food::StaticClass()))
    {
        // Check if there are any available actors in the pool
        if (FoodActorPool.Num() > 0)
        {
            //Pop the last actor from the array to return it
            ATripHoldableActor_Food* FoodActor = FoodActorPool.Pop();
            if (FoodActor)
            {
                FoodActor->SetActorDormancy(false);
                UE_LOG(LogTemp, Log, TEXT("A Food Actor has been taken from the actor pool."));
                return FoodActor;
            }
        }
    }

    else
    {
        if (PlateActorPool.Num() > 0)
        {
            //Pop the last actor from the array to return it
            ATripHoldableActor_Plate* PlateActor = PlateActorPool.Pop();
            if (PlateActor)
            {
                PlateActor->SetActorDormancy(false);
                UE_LOG(LogTemp, Log, TEXT("A Plate Actor has been taken from the actor pool."));
                return PlateActor;
            }
        }
    }

    //If there is no actor to get from the pool, return a nullptr
    return nullptr;
}

void UTripActorPool::ReturnActorToPool(ATripHoldableActor* ActorToPool)
{
    ATripHoldableActor_Food* FoodActor = Cast<ATripHoldableActor_Food>(ActorToPool);
    if (FoodActor)
    {
        FoodActorPool.Add(FoodActor);

        //Make this actor invisible and unusable once it has been returned to the pool
        FoodActor->SetReturnPool(this);
        FoodActor->SetActorDormancy(true);

        UE_LOG(LogTemp, Log, TEXT("A Food Actor has been returned to the actor pool."));
    }

    else {
        ATripHoldableActor_Plate* PlateActor = Cast <ATripHoldableActor_Plate>(ActorToPool);

        PlateActorPool.Add(PlateActor);

        //Make this actor invisible and unusable once it has been returned to the pool
        PlateActor->SetReturnPool(this);
        PlateActor->SetActorDormancy(true);

        UE_LOG(LogTemp, Log, TEXT("A Plate Actor has been returned to the actor pool."));
    }
    
}