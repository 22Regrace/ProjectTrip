// Fill out your copyright notice in the Description page of Project Settings.


#include "TripCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "TripInteractionComponent.h"
#include "TripHoldableActor.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ATripCharacter::ATripCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	InteractComp = CreateDefaultSubobject<UTripInteractionComponent>("InteractComp");

}

void ATripCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AActor* FocusedActor = InteractComp->FocusedActor;
	if(FocusedActor && FocusedActor->Implements<UTripInteractionInterface>())
	{
		ITripInteractionInterface::Execute_HighlightFocusedActor(FocusedActor);
	}
}

// Called to bind functionality to input
void ATripCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (InputComp) 
	{
		InputComp->BindAction(Input_Move, ETriggerEvent::Triggered, this, &ATripCharacter::Move);
		InputComp->BindAction(Input_TogglePickUpInteract, ETriggerEvent::Triggered, this, &ATripCharacter::TogglePickUpInteract);
		InputComp->BindAction(Input_ActionStationInteract, ETriggerEvent::Triggered, this, &ATripCharacter::ActionStationInteract);
	}
}

bool ATripCharacter::IsHoldingActor() const
{
	return !(HeldActor == nullptr);
}

ATripHoldableActor* ATripCharacter::GetHeldActor() const
{
	return HeldActor;
}

void ATripCharacter::ClearPlayerHeldActor()
{
	HeldActor = nullptr;
}

void ATripCharacter::PickUpActor(ATripHoldableActor* ActorToHold)
{
	if (ActorToHold) 
	{
		HeldActor = ActorToHold;

		HeldActor->AttachHeldActor(GetMesh(), TEXT("HeadSocket"));
	}
}

void ATripCharacter::DropActor()
{
	if (HeldActor) 
	{
		HeldActor->SetActorLocation((GetActorLocation() - GetActorForwardVector() * DropActorBehindDistance));
		HeldActor->GetMeshComp()->SetPhysicsLinearVelocity(FVector::ZeroVector);
		HeldActor->GetMeshComp()->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

		HeldActor->DetachHeldActor();
		ClearPlayerHeldActor();
	}
}

void ATripCharacter::Move(const FInputActionValue& InputValue)
{
	FRotator ControlRot = GetControlRotation();
	ControlRot.Pitch = 0.0f;
	ControlRot.Roll = 0.0f;

	const FVector2D AxisValue = InputValue.Get<FVector2D>();
	const FVector RightVector = FRotationMatrix(ControlRot).GetScaledAxis(EAxis::Y);

	AddMovementInput(ControlRot.Vector(), AxisValue.Y);
	AddMovementInput(RightVector, AxisValue.X);
}

void ATripCharacter::TogglePickUpInteract(const FInputActionValue& InputValue)
{
	if (InteractComp) 
	{
		InteractComp->TogglePickUpInteract();
	}
}

void ATripCharacter::ActionStationInteract(const FInputActionValue& InputValue)
{
	if (InteractComp)
	{
		InteractComp->ActionStationInteract();
	}
}
