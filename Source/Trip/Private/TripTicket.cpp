// Fill out your copyright notice in the Description page of Project Settings.


#include "TripTicket.h"
#include "TripGameState_Level.h"
#include "Components/WidgetComponent.h"
#include "Blueprint/UserWidget.h"
#include "TripTicketWidget.h"

void UTripTicket::Initialize(const TArray<FGameplayTagContainer> TagContainers, int32 TicketValue, UTexture2D* TicketTexture, UObject* WorldContextObject, int32 Time)
{
	UpperTimeThreshold = UpperTimeThresholdPercentage * Time;
	MiddleTimeThreshold = MiddleTimeThresholdPercentage * Time;

	TicketActiveTagContainers = TagContainers;
	CoinValue = TicketValue;
	Texture = TicketTexture;
	World = WorldContextObject->GetWorld();
	TotalTime = Time;

	if (ensure(World))
	{
		World->GetTimerManager().SetTimer(TimerHandle_TicketTime, this, &UTripTicket::TicketTimerElapsed, TotalTime);
	}
	PrintTicketInfo();

	if (TicketWidgetClass)
	{		
		TicketWidget = CreateWidget<UTripTicketWidget>(World, TicketWidgetClass);

		if (TicketWidget)
		{
			TicketWidget->InitializeTicketWidget(Texture, TotalTime);
		}
	}	
}

void UTripTicket::PrintTicketInfo()
{
	if (GEngine)
	{
		// Start by constructing a string to hold all the tag information
		FString TicketInfo = TEXT("Ingredients: \n");

		for (const FGameplayTagContainer& TagContainer : TicketActiveTagContainers)
		{
			for (const FGameplayTag& Tag : TagContainer)
			{
				TicketInfo += Tag.ToString(); // Convert each FGameplayTag to a string
				TicketInfo += TEXT(" ");
			}
			TicketInfo += TEXT("\n");
		}

		TicketInfo += FString::Printf(TEXT("Time Remaining: %.0f seconds"), World->GetTimerManager().GetTimerRemaining(TimerHandle_TicketTime));
		UE_LOG(LogTemp, Log, TEXT("%s"), *TicketInfo);
	}
}

int32 UTripTicket::GetTicketCoinValue()
{
	return CoinValue;
}

void UTripTicket::ClearTicketTimer()
{
	World->GetTimerManager().ClearTimer(TimerHandle_TicketTime);
}

int32 UTripTicket::CalculateTip(int32 TipMultiplier)
{
	float TimeRemaining = GetTicketTimeRemaining();
	
	const int32 UpperBaseTip = 8;
	const int32 MiddleBaseTip = 5;
	const int32 LowerBaseTip = 3;


	int32 BaseTip;

	if (TimeRemaining > UpperTimeThreshold)
	{
		BaseTip = UpperBaseTip;
	}
	else if (TimeRemaining > MiddleTimeThreshold)
	{
		BaseTip = MiddleBaseTip;
	}
	else
	{
		BaseTip = LowerBaseTip;
	}

	FString TipInfo;
	if(TipMultiplier>0)
	{
		TipInfo = FString::Printf(TEXT("Base Tip: %d, Tip Multiplier: %d, Total Tip: %d"), BaseTip, TipMultiplier, BaseTip * TipMultiplier);
		UE_LOG(LogTemp, Log, TEXT("%s"), *TipInfo);

		return BaseTip * TipMultiplier;
	}
	else
	{
		TipInfo = FString::Printf(TEXT("Base Tip: %d, Tip Multiplier: %d, Total Tip: %d"), BaseTip, TipMultiplier, BaseTip);
		UE_LOG(LogTemp, Log, TEXT("%s"), *TipInfo);
		return BaseTip;
	}
}

const UTexture2D* UTripTicket::GetTexture()
{
	return Texture;
}

const float UTripTicket::GetTicketTimeRemaining()
{
	return World->GetTimerManager().GetTimerRemaining(TimerHandle_TicketTime);
}

void UTripTicket::TicketTimerElapsed()
{
	UE_LOG(LogTemp, Log, TEXT("This ticket ran out of time."));

	if (World)
	{
		ATripGameState_Level* CurrentGameState = Cast<ATripGameState_Level>(World->GetGameState());

		if (CurrentGameState)
		{
			CurrentGameState->HandleExpiredTicket(this);
		}
	}
}
