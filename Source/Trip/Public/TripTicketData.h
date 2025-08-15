// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/Texture2D.h"
#include "GameplayTagContainer.h"
#include "TripTicketData.generated.h"

/**
 * 
 */
UCLASS()
class TRIP_API UTripTicketData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/// <summary>
	/// An array that contains all the active gameplaytags that a given ticket variation contains.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FGameplayTagContainer> ActiveTagContainers;

	/// <summary>
	/// the number of coins that will be added to the user's coins when a submitted order matches this ticket
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 CoinValue;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTexture2D* TicketTexture;
};
