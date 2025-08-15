// Fill out your copyright notice in the Description page of Project Settings.


#include "TripAICharacter.h"
#include "TripStation.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ATripAICharacter::ATripAICharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->MaxWalkSpeed = 300.0f;
}

void ATripAICharacter::Initialize(ATripStation* AITargetStation)
{
	TargetStation = AITargetStation;
}
