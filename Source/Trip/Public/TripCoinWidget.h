// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TripCoinWidget.generated.h"

class UTextBlock;

UCLASS()
class TRIP_API UTripCoinWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void UpdateScoreInWidget(int32 NewScore);

	UFUNCTION(BlueprintCallable)
	void UpdateTipMultiplierInWidget(int32 NewTipMultiplier);
protected:

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UTextBlock* Text_Score = nullptr;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UTextBlock* Text_TipMultiplier = nullptr;
};
