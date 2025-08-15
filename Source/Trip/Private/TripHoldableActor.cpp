// Fill out your copyright notice in the Description page of Project Settings.


#include "TripHoldableActor.h"
#include "TripCharacter.h"
#include "TripActorPool.h"

// Sets default values
ATripHoldableActor::ATripHoldableActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionProfileName(FName("Interactable"));

	MeshComp->BodyInstance.bOverrideMass = true;
	MeshComp->BodyInstance.SetMassOverride(350.0f);
}

void ATripHoldableActor::BeginPlay()
{
	Super::BeginPlay();
}


void ATripHoldableActor::SetReturnPool(UTripActorPool* ActorPool)
{
	ReturnPool = ActorPool;
}

void ATripHoldableActor::SetMesh(UStaticMesh* NewMesh)
{
	if (NewMesh)
	{
		if (MeshComp)
		{
			MeshComp->SetStaticMesh(NewMesh);
		}
	}
}

UStaticMeshComponent* ATripHoldableActor::GetMeshComp() const
{
	return MeshComp;
}

void ATripHoldableActor::SetActorDormancy(bool bIsDormant)
{
	MeshComp->SetSimulatePhysics(bIsDormant);
	MeshComp->SetEnableGravity(!bIsDormant);
	SetActorEnableCollision(!bIsDormant);
	SetActorHiddenInGame(bIsDormant);
	SetActorTickEnabled(!bIsDormant);
}

void ATripHoldableActor::CreateDynamicMaterials()
{
	//Resets the dynamic material array when mesh is changed
	DynamicMaterialArray.Reset();
	TArray<UMaterialInterface*> MaterialInterfaceArray = MeshComp->GetMaterials();

	for (int32 i = 0; i < MaterialInterfaceArray.Num(); i++)
	{
		if (ensure(MaterialInterfaceArray[i]))
		{
			if (!MaterialInterfaceArray[i]->IsA<UMaterialInstanceDynamic>())
			{
				DynamicMaterialArray.Add(UMaterialInstanceDynamic::Create(MaterialInterfaceArray[i], this));
				MeshComp->SetMaterial(i, DynamicMaterialArray[i]);
			}
			else
			{
				DynamicMaterialArray.Add(Cast<UMaterialInstanceDynamic>(MaterialInterfaceArray[i]));
				UE_LOG(LogTemp, Log, TEXT("This food already has a dynamic material!"));
			}
		}
	}
}

void ATripHoldableActor::HighlightFocusedActor_Implementation()
{
	for (int32 i = 0; i < DynamicMaterialArray.Num(); i++)
	{
		if (DynamicMaterialArray[i])
		{
			DynamicMaterialArray[i]->UMaterialInstanceDynamic::SetVectorParameterValue(HighlightParamName, HighlightColor);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(TimerHandle_HighlightActorTimer, this, &ATripHoldableActor::StopHighlightFocusedActor_Implementation, .05);
}

void ATripHoldableActor::StopHighlightFocusedActor_Implementation()
{
	for (int32 i = 0; i < DynamicMaterialArray.Num(); i++)
	{
		if (DynamicMaterialArray[i])
		{
			DynamicMaterialArray[i]->UMaterialInstanceDynamic::SetVectorParameterValue(HighlightParamName, FLinearColor(0, 0, 0, 0));
		}
	}

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_HighlightActorTimer);
}

void ATripHoldableActor::AttachHeldActor(USceneComponent* AttachComp, FName SocketName)
{
	//When the actor is attached to something, disable its collision and physics
	MeshComp->SetSimulatePhysics(false);
	SetActorEnableCollision(false);

	AttachToComponent(AttachComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
}

void ATripHoldableActor::DetachHeldActor()
{
	if (GetAttachParentActor())
	{
		//When the actor is detached from something, re-enable its collision and physics
		MeshComp->SetSimulatePhysics(true);
		SetActorEnableCollision(true);

		DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	}
}

void ATripHoldableActor::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
}

void ATripHoldableActor::DeleteFoodActor()
{
}
