#include "TripGameState_Level.h"
#include "TripTicket.h"
#include "TripHoldableActor_Plate.h"
#include "TripHoldableActor_Food.h"
#include "TripTicketData.h"
#include "Engine/DataTable.h"
#include "TripGameModeBase.h"
#include "Math/UnrealMathUtility.h"
#include "GameplayTagContainer.h"
#include "TripActorPool.h"
#include "TripSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Components/HorizontalBox.h"
#include "TripTicketWidget.h"
#include "TripGameInstance.h"
#include "TripCoinWidget.h"

ATripGameState_Level::ATripGameState_Level()
{	
	PrimaryActorTick.bCanEverTick = true;
}

void ATripGameState_Level::BeginPlay()
{
	//Start the level's completion timer
	RemainingLevelTime = StartingLevelTime;
	GetWorldTimerManager().SetTimer(LevelTimerHandle, this, &ATripGameState_Level::UpdateLevelTime, 1.0f, true);

	//Initialize the actor pool for this level
	LevelActorPool = NewObject<UTripActorPool>(this, UTripActorPool::StaticClass());
	LevelActorPool->InitializeActorPool();
	
	//Get the star thresholds for this level from the game instance
	UTripGameInstance* GameInstance = Cast<UTripGameInstance>(GetGameInstance());
	if (ensure(GameInstance))
	{
		if (ensure(GameInstance->StarThresholds.IsValidIndex(LevelID)))
		{
			LevelStarGoals = GameInstance->StarThresholds[LevelID].LevelStars;
		}
	}
	
	FString ContextString;
	TArray<FTicketDataTableRow*> TempTickets; // Temporary array to hold the pointers
	TicketDataTable->GetAllRows<FTicketDataTableRow>(ContextString, TempTickets);

	CreateAndShowMainHUDWidget();

	Super::BeginPlay();  // Call the base class's BeginPlay()

	// Copy the values from the TempTickets array (which holds pointers) to PossibleTickets
	for (FTicketDataTableRow* Row : TempTickets)
	{
		if (Row)
		{
			PossibleTickets.Add(*Row);  // Dereference the pointer and copy the value
		}
	}

	for (int32 i = 0; i < MaxNumOfTickets; i++)
	{
		GenerateTicket();
	}
}

void ATripGameState_Level::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); 
	
	UpdateTicketUI();	
}

UTripActorPool* ATripGameState_Level::GetLevelActorPool() const
{
	return LevelActorPool;
}

UDataTable* ATripGameState_Level::GetFoodDataTable() const
{
	return FoodDataTable;
}

void ATripGameState_Level::UpdateLevelTime()
{
	if (RemainingLevelTime > 0)
	{
		RemainingLevelTime -= 1;
	}
	else
	{
		GetWorldTimerManager().ClearTimer(LevelTimerHandle);
		EndLevel();
	}
}

void ATripGameState_Level::CreateAndShowMainHUDWidget()
{
	if (MainHUDWidgetClass && GetWorld())
	{
		MainHUDInstance = CreateWidget<UUserWidget>(GetWorld(), MainHUDWidgetClass);
		if (MainHUDInstance)
		{
			MainHUDInstance->AddToViewport();
		}
	}
}

void ATripGameState_Level::CheckOrder(ATripHoldableActor_Plate* SubmittedOrder)
{
	ATripHoldableActor_Food* SubmittedFood = Cast<ATripHoldableActor_Food>(SubmittedOrder->GetFoodActor());
	//Only check for correct order if submitted plate has food
	if (SubmittedFood)
	{
		bool bFoundCorrectOrder = true;

		for (int32 index = 0; index < Tickets.Num(); index++)
		{
			UTripTicket* CurrentTicket = Tickets[index];
			TArray<FGameplayTagContainer>& CurrentTicketActiveTagContainers = CurrentTicket->TicketActiveTagContainers;
			bFoundCorrectOrder = true;
			if (CurrentTicketActiveTagContainers.Num() == SubmittedFood->ActiveTagContainers.Num())
			{
				for (FGameplayTagContainer& TicketContainer : CurrentTicketActiveTagContainers)
				{
					bool bFoundMatchingContainer = false;
					for (FGameplayTagContainer& OrderContainer : SubmittedFood->ActiveTagContainers)
					{
						if (TicketContainer.HasAllExact(OrderContainer))
						{
							bFoundMatchingContainer = true;
							break;
						}
					}
					if (!bFoundMatchingContainer)
					{
						bFoundCorrectOrder = false;
						break;
					}
				}
				if (bFoundCorrectOrder)
				{
					Coins += CurrentTicket->GetTicketCoinValue() + CurrentTicket->CalculateTip(TipMultiplier);
					if (index == 0)
					{
						IncrementTipMultiplier();
						UE_LOG(LogTemp, Warning, TEXT("Incremented tip multiplier, now it is %d"), TipMultiplier);
					}
					else
					{
						ResetTipMultiplier();
						UE_LOG(LogTemp, Warning, TEXT("Reset tip multiplier, now it is %d"), TipMultiplier);

					}
					if (CurrentTicket->TicketWidget) 
					{
						RemoveTicketWidgetFromHUD(CurrentTicket->TicketWidget);
					}
					CurrentTicket->ClearTicketTimer();
					UE_LOG(LogTemp, Warning, TEXT("Cleared the ticket timer"));
					CurrentTicket->MarkPendingKill();
					Tickets.RemoveAt(index);
					GenerateTicket();
					UTripCoinWidget* CoinWidget = Cast<UTripCoinWidget>(MainHUDInstance->GetWidgetFromName(TEXT("Coins_Widget")));
					if (CoinWidget)
					{
						CoinWidget->UpdateScoreInWidget(Coins);
						CoinWidget->UpdateTipMultiplierInWidget(TipMultiplier);
					}

					UGameplayStatics::PlaySound2D(this, CorrectOrderSound);

					break;
				}
				else // this else will be hit if the submitted order is not correct (but does have the same amount of ingredients as the ticket)
				{
					ResetTipMultiplier();
					UTripCoinWidget* CoinWidget = Cast<UTripCoinWidget>(MainHUDInstance->GetWidgetFromName(TEXT("Coins_Widget")));
					if (CoinWidget)
					{
						CoinWidget->UpdateTipMultiplierInWidget(TipMultiplier);
					}
					UE_LOG(LogTemp, Warning, TEXT("Reset tip multiplier, now it is %d"), TipMultiplier);
				}
			}
			else // this else will be hit if the submitted order has a different amount of ingredients than the ticket
			{
				bFoundCorrectOrder = false;
				ResetTipMultiplier();
				UTripCoinWidget* CoinWidget = Cast<UTripCoinWidget>(MainHUDInstance->GetWidgetFromName(TEXT("Coins_Widget")));
				if (CoinWidget)
				{
					CoinWidget->UpdateTipMultiplierInWidget(TipMultiplier);
				}
				UE_LOG(LogTemp, Warning, TEXT("Reset tip multiplier, now it is %d"), TipMultiplier);
			}
		}
		if (!bFoundCorrectOrder)
		{
			UGameplayStatics::PlaySound2D(this, IncorrectOrderSound);
		}
	}
	else
	{
		UGameplayStatics::PlaySound2D(this, IncorrectOrderSound);
	}
	
	//Any time a plate is submitted, it should be broadcast for respawn after this timer
	FTimerHandle TempHandle;
	GetWorld()->GetTimerManager().SetTimer(TempHandle, this, &ATripGameState_Level::MulticastPlateRespawn_Implementation, PlateRespawnTime, false);
}

void ATripGameState_Level::HandleExpiredTicket(UTripTicket* TicketToDelete)
{
	if(TicketToDelete)
	{
		if (TicketToDelete->TicketWidget) 
		{
			RemoveTicketWidgetFromHUD(TicketToDelete->TicketWidget);		
		}

		Tickets.RemoveSingle(TicketToDelete);
		Coins = Coins - EXPIRED_ORDER_PENALTY;
		ResetTipMultiplier();
		GenerateTicket();

		UTripCoinWidget* CoinWidget = Cast<UTripCoinWidget>(MainHUDInstance->GetWidgetFromName(TEXT("Coins_Widget")));
		if (CoinWidget)
		{
			CoinWidget->UpdateScoreInWidget(Coins);
			CoinWidget->UpdateTipMultiplierInWidget(TipMultiplier);
		}
	}
}

void ATripGameState_Level::UpdateTicketUI()
{
	UHorizontalBox* HorizontalBox = Cast<UHorizontalBox>(MainHUDInstance->GetWidgetFromName(TEXT("Tickets_HorizontalBox")));
	TArray<UWidget*> HorizontalBoxChildren = HorizontalBox->GetAllChildren();
	
	for (int32 TicketIndex = 0; TicketIndex < MaxNumOfTickets; TicketIndex++) 
	{
		UTripTicket* CurrentTicket = Tickets[TicketIndex];
		if (CurrentTicket && HorizontalBoxChildren[TicketIndex])
		{
			UTripTicketWidget* TicketUI = Cast< UTripTicketWidget>(HorizontalBoxChildren[TicketIndex]);
			if (TicketUI) 
			{
				TicketUI->UpdateProgressBar(CurrentTicket->GetTicketTimeRemaining());

				if (CurrentTicket->GetTicketTimeRemaining() > CurrentTicket->UpperTimeThreshold)
				{
					TicketUI->ChangeProgressBarColor(FColor::Green);
				}
				else if (CurrentTicket->GetTicketTimeRemaining() > CurrentTicket->MiddleTimeThreshold)
				{
					TicketUI->ChangeProgressBarColor(FColor::Yellow);
				}
				else 
				{
					TicketUI->ChangeProgressBarColor(FColor::Red);
				}
			}
		}
	}
}

void ATripGameState_Level::RemoveTicketWidgetFromHUD(UTripTicketWidget* TicketWidget)
{
	if (TicketWidget) 
	{
		UHorizontalBox* HorizontalBox = Cast<UHorizontalBox>(MainHUDInstance->GetWidgetFromName(TEXT("Tickets_HorizontalBox")));

		if (HorizontalBox) 
		{
			if (HorizontalBox->HasChild(TicketWidget)) 
			{
				HorizontalBox->RemoveChild(TicketWidget);
			}
		}
	}
}

void ATripGameState_Level::IncrementTipMultiplier()
{
	TipMultiplier = FMath::Clamp(TipMultiplier + 1, TipMultiplierMin, TipMultiplierMax);
}

void ATripGameState_Level::ResetTipMultiplier()
{
	TipMultiplier = TipMultiplierMin;
}

void ATripGameState_Level::GenerateTicket()
{
	int32 RandomPosition = FMath::RandRange(0, PossibleTickets.Num() - 1);
	FTicketDataTableRow Row = PossibleTickets[RandomPosition];
	UTripTicketData* TicketData = Row.TicketData;
	if(TicketData)
	{
		TArray<FGameplayTagContainer>& TagContainers = TicketData->ActiveTagContainers;

		UTripTicket* NewTicket = NewObject<UTripTicket>(GetWorld(), TicketClass);
		if (NewTicket)
		{
			// Initialize the new ticket with the required values
			NewTicket->Initialize(TagContainers, TicketData->CoinValue, TicketData->TicketTexture, this, TicketTime);

			// Add the initialized ticket to the Tickets array
			Tickets.Add(NewTicket);

			if (MainHUDInstance)
			{
				// Find the HorizontalBox within the MainHUDInstance Blueprint
				UHorizontalBox* HorizontalBox = Cast<UHorizontalBox>(MainHUDInstance->GetWidgetFromName(TEXT("Tickets_HorizontalBox")));

				if (HorizontalBox)
				{
					if (NewTicket->TicketWidgetClass) 
					{
						if (NewTicket->TicketWidget)
						{
							// Add the widget to the HorizontalBox
							HorizontalBox->AddChildToHorizontalBox(Cast<UWidget>(NewTicket->TicketWidget));							
						}
					}
				}
			}
		}
	}
}

void ATripGameState_Level::MulticastPlateRespawn_Implementation()
{
	//Broadcast that a plate needs to be respawned, so that the plate respawn station can add it.
	OnPlateRespawn.Broadcast();
}

void ATripGameState_Level::EndLevel_Implementation()
{
	ATripGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATripGameModeBase>(); 
	if (ensure(GameMode))
	{
		GameMode->WriteSaveGame();
	}
}

void ATripGameState_Level::SaveGameState_Implementation(UTripSaveGame* SaveGame)
{
	if (ensure(SaveGame))
	{
		//Checks that the levelID is valid
		if (LevelID <= SaveGame->HighScores.Num() && LevelID >= FIRST_LEVELID_INDEX)
		{
			//Saves the high score for the level
			if (Coins > SaveGame->HighScores[LevelID])
			{
				SaveGame->HighScores[LevelID] = Coins;
			}
			
			//Checks how many of the star thresholds were met for the level.
			for (int32 i = 0; i < LevelStarGoals.Num(); i++)
			{
				if (Coins >= LevelStarGoals[i])
				{
					StarsEarned++;
				}
			}

			//Saves corresponding star amount
			if (StarsEarned > SaveGame->StarCounts[LevelID])
			{
				SaveGame->StarCounts[LevelID] = StarsEarned;
			}

			UE_LOG(LogTemp, Display, TEXT("\n Level High Score: %d \n Level High Star Count: %d"),
				SaveGame->HighScores[LevelID], SaveGame->StarCounts[LevelID]);

			UTripGameInstance* GameInstance = Cast<UTripGameInstance>(GetGameInstance());

			if (ensure(GameInstance))
			{
				GameInstance->CurrentStars = StarsEarned;
				GameInstance->CurrentScore = Coins;
				GameInstance->NumCurrentLevel = LevelID;
			}
		}
	}
}