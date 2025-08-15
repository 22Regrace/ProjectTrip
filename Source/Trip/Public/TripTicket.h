// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "UObject/Object.h"
#include "TripTicket.generated.h"

class UTripTicketWidget;

UCLASS(Blueprintable, BlueprintType)
class TRIP_API UTripTicket : public UObject
{
	GENERATED_BODY()
public:
	
	// Function to initialize the ticket with necessary values
	void Initialize(const TArray<FGameplayTagContainer> TagContainers, int32 TicketValue, UTexture2D* TicketTexture, UObject* WorldContextObject, int32 Time);

	/// <summary>
	/// Prints the ticket info - will not be necessary when the UI is added
	/// </summary>
	void PrintTicketInfo();

	/// <summary>
	/// Gets the ticket's value
	/// </summary>
	/// <returns> Returns the value of value </returns>
	int32 GetTicketCoinValue();

	/// <summary>
	/// The gameplay tags that the ticket will require a submitted order to have to be correct
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OrderTags")
	TArray<FGameplayTagContainer> TicketActiveTagContainers = { };

	void ClearTicketTimer();

	/// <summary>
	/// Will calculate the tip based on the time left on the ticket and the tip multiplier
	/// </summary>
	/// <param name="TipMultiplier"> the tip multiplier (based on number of correctly prioritized orders, calculated in TripGameState_Level) </param>
	/// <returns> the tip to add to the score </returns>
	int32 CalculateTip(int32 TipMultiplier);

	/// <summary>
	/// Gets the texture of the ticket
	/// </summary>
	/// <returns> the texture of the ticket </returns>
	const UTexture2D* GetTexture();

	/// <summary>
	/// Gets the timer remaining on the ticket
	/// </summary>
	/// <returns></returns>
	UFUNCTION(BlueprintCallable)
	const float GetTicketTimeRemaining();

	UPROPERTY(BlueprintReadOnly)
	float UpperTimeThreshold = 60;
	
	UPROPERTY(BlueprintReadOnly)
	float MiddleTimeThreshold = 30;
	
	UPROPERTY(BlueprintReadOnly)
	int32 TotalTime = 90;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UTripTicketWidget> TicketWidgetClass;

	UPROPERTY()
	UTripTicketWidget* TicketWidget = nullptr;

protected:

	const float UpperTimeThresholdPercentage = .66f;
	const float MiddleTimeThresholdPercentage = .33f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTexture2D* Texture = nullptr;

	int32 CoinValue = 40;

	FTimerHandle TimerHandle_TicketTime;

	UFUNCTION()
	void TicketTimerElapsed();

	/// <summary>
	/// A reference to the world, will be set in initialize using the object provided for context - needed so the timers can be set
	/// </summary>
	UWorld* World;
};
