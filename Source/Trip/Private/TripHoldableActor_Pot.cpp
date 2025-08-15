// Fill out your copyright notice in the Description page of Project Settings.


#include "TripHoldableActor_Pot.h"
#include "TripHoldableActor_Food.h"
#include "TripActionComponent.h"
#include "TripCharacter.h"
#include "TripStation_Burner.h"
#include "Components/WidgetComponent.h"

ATripHoldableActor_Pot::ATripHoldableActor_Pot()
{
	ActionComp = CreateDefaultSubobject<UTripActionComponent>("ActionComp");

    NumFoodWidgetComp = CreateDefaultSubobject<UWidgetComponent>("NumFoodWidget");
    NumFoodWidgetComp->SetupAttachment(MeshComp);

    MeshComp->BodyInstance.bOverrideMass = true;
    MeshComp->BodyInstance.SetMassOverride(100000.0f);
}

void ATripHoldableActor_Pot::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    if (ensure(ActionComp))
    {
        ActionComp->OnActionCompleted.AddDynamic(this, &ATripHoldableActor_Pot::OnActionCompleted);
    }
}

void ATripHoldableActor_Pot::BeginPlay()
{
    Super::BeginPlay();

    CreateDynamicMaterials();
}

bool ATripHoldableActor_Pot::CanStartAction() const
{
    if (HeldFood)
    {
        // Returns true if the max number of ingredients have been reached
        return NumHeldFood == MaxNumHeldFood;
    }

    return false;
}

bool ATripHoldableActor_Pot::SetFoodActor(ATripHoldableActor_Food* NewFoodActor)
{
    if (CheckCanFoodBeSet(NewFoodActor))
    {
        ATripCharacter* OwningCharacter = Cast<ATripCharacter>(NewFoodActor->GetAttachParentActor());
        if (ensure(OwningCharacter))
        {
            bool bWasPotEmpty = false;

            // Sets HeldFood to the NewFoodActor if the pot was empty before
            if (HeldFood == nullptr)
            {
                NewFoodActor->ActiveTagContainers[0].RemoveTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped")));
                NewFoodActor->ActiveTagContainers[0].AddTag(FGameplayTag::RequestGameplayTag(FName("Status.InPot")));

                HeldFood = NewFoodActor;
                HeldFood->DetachHeldActor();
                OwningCharacter->ClearPlayerHeldActor();

                // Attached the first ingredient to the pot and updates the mesh
                HeldFood->AttachHeldActor(MeshComp, TEXT("InPotSocket"));
                HeldFood->UpdateActorState();

                bWasPotEmpty = true;
            }

            // Checks to see if the ingredient trying to be added is the same as the ingredients already in the pot
            if (NewFoodActor->ActiveTagContainers[0].GetByIndex(0) == HeldFood->ActiveTagContainers[0].GetByIndex(0))
            {
                NumHeldFood++;

                if (!bWasPotEmpty)
                {
                    NewFoodActor->ActiveTagContainers[0].RemoveTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped")));
                    NewFoodActor->ActiveTagContainers[0].AddTag(FGameplayTag::RequestGameplayTag(FName("Status.InPot")));

                    HeldFood->ActiveTagContainers.Add(NewFoodActor->ActiveTagContainers[0]);
                    NewFoodActor->DeleteFoodActor();
                    OwningCharacter->ClearPlayerHeldActor();
                }

                if (NumHeldFood == MaxNumHeldFood)
                {
                    // If the pot is already on a burner and has the max ingredients, start the action
                    if (AttachedBurner)
                    {
                        AttachedBurner->SetAttachedActor(this);
                    }
                }

                // Checks if the widget component can be displayed for the pot
                // A recipe only calling for one ingredinet does not need to know how many are existing in the pot
                if (MaxNumHeldFood > 1 && NumFoodWidgetComp)
                {
                    // If this is the first ingredient added, show the widget
                    if (bWasPotEmpty)
                    {
                        NumFoodWidgetComp->SetVisibility(true);
                    }

                    if (NumFoodWidgetComp->IsVisible())
                    {
                        // Update the widget showing the number of ingredients in the pot
                        UpdateNumFoodWidget();
                    }
                }

                return true;
            }
        }
    }

    return false;
}

void ATripHoldableActor_Pot::CombinePlate(ATripHoldableActor_Plate* CombinePlate)
{
    if (CombinePlate)
    {
        // Checks to make sure the plate isn't dirty
        if (!CombinePlate->GetIsDirty())
        {
            if (HeldFood)
            {
                // Sets the food on the plate if the food is cooked and the plate is empty
                if (GetIsFoodCooked())
                {
                    if (CombinePlate->SetFoodActor(HeldFood))
                    {
                        //Stop this action early since the food is no longer in the pot
						if (ensure(ActionComp))
                        {
                            ActionComp->StopAction(false);
                        }

                        NumHeldFood = 0;
                        HeldFood = nullptr;
                    }
                }
            }
        }
    }
}

void ATripHoldableActor_Pot::DeleteFoodActor()
{
    if (HeldFood)
    {
        HeldFood->DetachHeldActor();
        HeldFood->DeleteFoodActor();
        HeldFood = nullptr;
        NumHeldFood = 0;

        //Stop the action early as the food has been thrown away
        if (ensure(ActionComp))
        {
            ActionComp->StopAction(false);
            ClearNumFoodWidget();
        }
    }
}

void ATripHoldableActor_Pot::TogglePickUpInteract_Implementation(APawn* InstigatorPawn)
{
    ATripCharacter* InstigatorPlayer = Cast<ATripCharacter>(InstigatorPawn);
    if (ensure(InstigatorPlayer))
    {
        // Checks if the player is holding an actor
        if (InstigatorPlayer->IsHoldingActor())
        {
            // If plate, try to put the food in the pot on the plate
            ATripHoldableActor_Plate* PlateActor = Cast<ATripHoldableActor_Plate>(InstigatorPlayer->GetHeldActor());
            if (PlateActor)
            {
                CombinePlate(PlateActor);
            }
            else
            {
                ATripHoldableActor_Food* FoodActor = Cast<ATripHoldableActor_Food>(InstigatorPlayer->GetHeldActor());
                if (FoodActor)
                {
                    // Try to put ingredients in pot
                    SetFoodActor(FoodActor);
                }
            }
        }
        // If not, the player should pick up this actor
        else
        {
            InstigatorPlayer->PickUpActor(this);
        }
    }
}

void ATripHoldableActor_Pot::HighlightFocusedActor_Implementation()
{
    //Highlights the pot
    Super::HighlightFocusedActor_Implementation();

    //Highlights food in pot
    if (HeldFood)
    {
        ITripInteractionInterface::Execute_HighlightFocusedActor(HeldFood);
    }
}

void ATripHoldableActor_Pot::OnActionCompleted()
{
    if (HeldFood)
    {
        TArray<FGameplayTagContainer>& PotIngredientContainers = HeldFood->ActiveTagContainers;

        // Changes the gameplay tags to reflect a burnt status if foods are already cooked
        if (PotIngredientContainers[INITIAL_INGREDIENT_INDEX].HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Cooked"))))
        {
            for (int32 CurrentIngredient = 0; CurrentIngredient < PotIngredientContainers.Num(); CurrentIngredient++)
            {
                PotIngredientContainers[CurrentIngredient].RemoveTag(FGameplayTag::RequestGameplayTag(FName("Status.Cooked")));
                PotIngredientContainers[CurrentIngredient].AddTag(FGameplayTag::RequestGameplayTag(FName("Status.Burnt")));
            }
        }

        // Changes the gameplay tags to reflect a cooked status
        if (PotIngredientContainers[INITIAL_INGREDIENT_INDEX].HasTag(FGameplayTag::RequestGameplayTag(FName("Status.InPot"))))
        {
            for (int32 CurrentIngredient = 0; CurrentIngredient < PotIngredientContainers.Num(); CurrentIngredient++)
            {
                PotIngredientContainers[CurrentIngredient].RemoveTag(FGameplayTag::RequestGameplayTag(FName("Status.InPot")));
                PotIngredientContainers[CurrentIngredient].AddTag(FGameplayTag::RequestGameplayTag(FName("Status.Cooked")));
            }

            //Starts another cook action, this time food will burn.
            UTripActionComponent* CookingAction = UTripActionComponent::GetAction(this);
            if (ensure(CookingAction))
            {
                CookingAction->StartAction();
            }
        }

        HeldFood->UpdateActorState();

        UE_LOG(LogTemp, Log, TEXT("Pot cooked"));
    }

}

void ATripHoldableActor_Pot::SetMaxNumHeldFood(int32 Max)
{
    if (HeldFood == nullptr)
    {
        MaxNumHeldFood = Max;
    }
}

bool ATripHoldableActor_Pot::CheckCanFoodBeSet(ATripHoldableActor_Food* NewFoodActor)
{
    // Checks whether the pot is currently cooking, whether the pot is already cooked, and whether the pot is full
    if (!ActionComp->GetIsActionRunning() && !GetIsFoodCooked() && !CheckIsPotFull())
    {
        // Checks to see if the food trying to be put in is cookable
        if (NewFoodActor->AllowedActionTags.Num() > 0 && NewFoodActor->AllowedActionTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Cooked"))))
        {
            // Checks to see if the food trying to be put in must be chopped first
            if (NewFoodActor->AllowedActionTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped"))))
            {
                if (!(NewFoodActor->ActiveTagContainers.Num() > 0) || !(NewFoodActor->ActiveTagContainers[0].HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Chopped")))))
                {
                    return false;
                }

                // If it must be chopped, the pot needs 3 of the ingredient
                SetMaxNumHeldFood(3);
            }
            else
            {
                // If it does not have to be chopped, the pot only needs 1 ingredient
                SetMaxNumHeldFood(1);
            }

            return true;
        }
    }

    return false;
}

bool ATripHoldableActor_Pot::GetIsFoodCooked() const
{
    if (HeldFood)
    {
        //Does the food in the pot currently has the "Status.Cooked" tag?
        return HeldFood->ActiveTagContainers[INITIAL_INGREDIENT_INDEX].HasTag(FGameplayTag::RequestGameplayTag(FName("Status.Cooked")));
    }
    return false;
}

void ATripHoldableActor_Pot::ClearHeldFood()
{
    if (HeldFood)
    {
        HeldFood->DetachHeldActor();
        HeldFood = nullptr;
        NumHeldFood = 0;

        //Stop the action early as the food has been thrown away
        if (ensure(ActionComp))
        {
            ActionComp->StopAction(false);
        }
    }
}

void ATripHoldableActor_Pot::SetAttachedBurner(ATripStation_Burner* Burner)
{
    AttachedBurner = Burner;
}

bool ATripHoldableActor_Pot::CheckIsPotFull() const
{
    return NumHeldFood == MaxNumHeldFood;
}
