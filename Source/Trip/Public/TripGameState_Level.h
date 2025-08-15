// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/DataAsset.h"
#include "TripGameState_Level.generated.h"

#define EXPIRED_ORDER_PENALTY 30
#define FIRST_LEVELID_INDEX 0

class UTripScore;
class UTripTicket;
class ATripHoldableActor_Plate;
class UDataTable;
class UTripActorPool;
class UTripSaveGame;
class USoundCue;
struct FTicketDataTableRow;
struct FGameplayTagContainer;
class UTripTicketWidget;

UENUM(BlueprintType)
enum ELevelNames
{
	ELN_LevelOne_House,
	ELN_LevelTwo_Paris,
	ELN_LevelThree_EasternVillage
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlateRespawn);

UCLASS()
class TRIP_API ATripGameState_Level : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	ATripGameState_Level();

	// Set this in the editor to reference your Blueprint widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> MainHUDWidgetClass;

	// Stores the widget instance
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UUserWidget* MainHUDInstance = nullptr;	

	/// <summary>
	/// The star goals set for the level. These goals are checked against the score on level completion.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<int32> LevelStarGoals = { 60, 140, 250 };

	/// <summary>
	/// The event to broadcast when a plate should be respawned.
	/// </summary>
	UPROPERTY(BlueprintAssignable)
	FOnPlateRespawn OnPlateRespawn;

	/// <summary>
	/// Checks if the submitted order matches a ticket. If the submitted order is correct it stops the timer, deletes the ticket, and generates a new ticket.
	/// Points are awarded based on time and order value.
	/// </summary>
	/// <param name="SubmittedOrder"></param>
	void CheckOrder(ATripHoldableActor_Plate* SubmittedOrder);

	/// <summary>
	/// Subtracts from the score, resets the tip multiplier, removes the provided ticket from the array of tickets, and generates a new ticket to replace it 
	/// </summary>
	/// <param name="TicketToDelete"> The ticket to delete </param>
	void HandleExpiredTicket(UTripTicket* TicketToDelete);

	/// Gets this level's actor pool.
	/// </summary>
	/// <returns> This level's actor pool. </returns>
	UTripActorPool* GetLevelActorPool() const;

	/// <summary>
	/// Gets this level's food data table.
	/// </summary>
	/// <returns> The data table which holds the meshes of every food combination possible in this level.</returns>
	UDataTable* GetFoodDataTable() const;

	/// <summary>
	/// Compares the score of the level against saved score and determines if highscore and stars need to be updated
	/// </summary>
	/// <param name="SaveGame"></param>
	UFUNCTION(BlueprintNativeEvent)
	void SaveGameState(UTripSaveGame* SaveGame);

	/// <summary>
	/// The level ID as an enum. This is the level slot where the level highscore and stars will be shown.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TEnumAsByte<ELevelNames> LevelID = ELN_LevelOne_House;
	
protected:

	void CreateAndShowMainHUDWidget();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	/// <summary>
	/// The amount of time until the level ends, i.e. the initial value of RemainingLevelTime.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 StartingLevelTime = 150;

	/// <summary>
	/// The time remaining until the level is ended, set to the starting level time in BeginPlay.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 RemainingLevelTime = 150;

	/// <summary>
	/// The data table that contains all of the possible variations of a ticket in a level.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tickets")
	UDataTable* TicketDataTable = nullptr;

	/// <summary>
	/// The data table which contains the meshes of every possible food combination in the level.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UDataTable* FoodDataTable = nullptr;
		
	/// <summary>
	/// Holds all of the data from the data table
	/// </summary>
	UPROPERTY()
	TArray<FTicketDataTableRow> PossibleTickets;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tickets")
	TSubclassOf<UTripTicket> TicketClass;


	/// <summary>
	/// An array of the generated tickets in a level
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<TObjectPtr<UTripTicket>> Tickets;

	/// <summary>
	/// The amount of time until each ticket expires.
	/// </summary>
	UPROPERTY(EditDefaultsOnly)
	int32 TicketTime = 90;

	UFUNCTION()
	void UpdateTicketUI();

	UFUNCTION()
	void RemoveTicketWidgetFromHUD(UTripTicketWidget* TicketWidget);

	/// <summary>
	/// Will be multiplied by the tip if TipMultiplier is >0
	/// </summary>
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int32 TipMultiplier = 0;

	/// <summary>
	/// the minimum value of TipMultiplier
	/// </summary>
	const int32 TipMultiplierMin = 0;

	/// <summary>
	/// the maximum value of TipMultiplier
	/// </summary>
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int32 TipMultiplierMax = 4;

	/// <summary>
	/// Will increment the value of TipMultiplier by one if the incremented value is less than or equal to 4
	/// </summary>
	void IncrementTipMultiplier();

	/// <summary>
	/// Resets TipMultiplier to 0
	/// </summary>
	void ResetTipMultiplier();

	/// <summary>
	/// Creates a ticket
	/// TODO: figure out how many orders to generate and when to generate them (for now, generating 3 orders and replacing completed orders)
	/// https://irongalaxy.atlassian.net/browse/TRIP-51
	/// </summary>
	void GenerateTicket();

	/// <summary>
	/// The maximum number of tickets in the game at a given time
	/// </summary>
	int32 MaxNumOfTickets = 3;

	/// <summary>
	/// The amount of time between a plate being turned in and it respawning, in seconds.
	/// </summary>
	UPROPERTY(EditAnywhere)
	int32 PlateRespawnTime = 30;

	/// <summary>
	/// Coins are earned in a level through completing correct orders. Incorrect orders subtract from the coin total.
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 Coins = 0;

	/// <summary>
	/// Stars are awarded by earning more coins than the threshold. 
	/// </summary>
	UPROPERTY(BlueprintReadOnly)
	int32 StarsEarned = 0;

	/// <summary>
	/// The sound made when a correct order is submitted
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	USoundBase* CorrectOrderSound = nullptr;

	/// <summary>
	/// The sound made when an incorrect order is submitted
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	USoundBase* IncorrectOrderSound = nullptr;

	/// <summary>
	/// The current level's pool of actors to spawn in.
	/// </summary>
	UPROPERTY()
	UTripActorPool* LevelActorPool = nullptr;

	/// <summary>
	/// The function to broadcast the plate respawning event.
	/// </summary>
	UFUNCTION(NetMulticast, Reliable)
	void MulticastPlateRespawn();

	/// <summary>
	/// The TimerHandle for the overall level time.
	/// </summary>
	FTimerHandle LevelTimerHandle;

	/// <summary>
	/// Updates the level timer.
	/// </summary>
	void UpdateLevelTime();

	/// <summary>
	/// Ends the level and progresses to the next screen. BlueprintNative as this is mostly used in BP to change screens.
	/// </summary>
	UFUNCTION(BlueprintNativeEvent)
	void EndLevel();
};
