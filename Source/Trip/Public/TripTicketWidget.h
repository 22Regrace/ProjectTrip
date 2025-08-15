// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TripTicketWidget.generated.h"

class USizeBox;
class UImage;
class UProgressBar;
class UTexture2D;

UCLASS()
class TRIP_API UTripTicketWidget : public UUserWidget
{
	GENERATED_BODY()

public: 
	UFUNCTION()
	void InitializeTicketWidget(UTexture2D* Texture, float NewMaxTime);

	UFUNCTION()
	void ChangeProgressBarColor(FLinearColor Color);

	UFUNCTION()
	void UpdateTexture(UTexture2D* Texture);

	UFUNCTION()
	void UpdateProgressBar(float Time);

protected:

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

	float MaxTime;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UImage* TicketImage = nullptr;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UProgressBar* TicketTimeProgressBar = nullptr;

	/// <summary>
	/// The main sizebox with the progress bar and ticket image of the widget.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USizeBox* WidgetSizeBox = nullptr;

};
