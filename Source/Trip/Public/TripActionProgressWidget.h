// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TripActionProgressWidget.generated.h"

class USizeBox;
class UTripAction;
/**
 * 
 */
UCLASS()
class TRIP_API UTripActionProgressWidget : public UUserWidget
{
	GENERATED_BODY()

public: 

	/// <summary>
	/// Activates the progress bar of the widget, implemented in BP.
	/// </summary>
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void StartActionProgress(UTripAction* ActionToStart, bool bIsBurning);

protected:

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

	/// <summary>
	/// The Y offset from the actor this widget is attached to.
	/// </summary>
	UPROPERTY(EditAnywhere)
	float ActorYOffset = 15.0f;

	/// <summary>
	/// The actor this widget is attached to, set in the BP of whatever creates this widget.
	/// </summary>
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UTripAction* AttachedAction = nullptr;

	/// <summary>
	/// The main sizebox with the progress bar of the widget.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USizeBox* WidgetSizeBox = nullptr;
	
};
