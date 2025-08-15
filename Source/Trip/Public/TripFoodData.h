// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "TripFoodData.generated.h"

class UStaticMesh;

UCLASS()
class TRIP_API UTripFoodData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	/// <summary>
	/// The static mesh of the food.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMesh* FoodMesh = nullptr;

	/// <summary>
	/// An array that contains all the active gameplaytags that a given order variation contains.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FGameplayTagContainer> ActiveTagContainers;

	/// <summary>
	/// All blocked gameplaytags which cannot combine with a given order variation.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTagContainer BlockedTags;

	/// <summary>
	/// All the actions that a food can complete.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTagContainer AllowedActionTags;

	/// <summary>
	/// All the materials of the food mesh
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UMaterial*> FoodMaterials = {};

};