// Fill out your copyright notice in the Description page of Project Settings.


#include "TripAction.h"

void UTripAction::StartAction()
{
	if (!bIsActionRunning)
	{
		bIsActionRunning = true; 

		UE_LOG(LogTemp, Log, TEXT("Station Action started"));
	}
}

bool UTripAction::UpdateAction(float DeltaTime)
{
	// Increases the progress a set interpolation speed
	Progress = FMath::FInterpConstantTo(Progress, 1, DeltaTime, InterpSpeed);

	UE_LOG(LogTemp, Log, TEXT("Action progress: %f"), Progress);

	// Returns true if the action is completed, meaning the progress reached its max of 1
	if (FMath::IsNearlyEqual(Progress, 1))
	{
		StopAction();

		return true;
	}

	return false;
}

void UTripAction::PauseAction()
{
	if (bIsActionRunning) 
	{
		bIsActionRunning = false;

		UE_LOG(LogTemp, Log, TEXT("Station Action paused"));
	}
}

void UTripAction::StopAction()
{
	Progress = 0;
	bIsActionRunning = false;
}

bool UTripAction::GetIsActionRunning() const 
{
	return bIsActionRunning;
}

bool UTripAction::GetIsPaused() const
{
	if (!bIsActionRunning)
	{
		if (Progress > 0)
		{
			return true;
		}
	}

	return false;
}
