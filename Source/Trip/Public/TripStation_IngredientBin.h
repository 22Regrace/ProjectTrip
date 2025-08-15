// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TripStation.h"
#include "GameplayTagContainer.h"
#include "TripStation_IngredientBin.generated.h"

class ATripCharacter;
class UTripActorPool;

/**
 * 
 */
UCLASS()
class TRIP_API ATripStation_IngredientBin : public ATripStation
{
	GENERATED_BODY()
	
protected:
	
	/// <summary>
	/// The interaction for a player not holding anything and this station when not holding anything, which causes the player to pick up the ingredient from this bin.
	/// </summary>
	/// <param name="InstigatorPlayer"></param>
	virtual void InteractStationEmptyHandsEmpty(ATripCharacter* InstigatorPlayer) override;

	/// <summary>
	/// The tags which this bin should grant any new food item, i.e. the food which will be given to the player from this bin.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer GrantedFoodTags = FGameplayTagContainer::EmptyContainer;
};
