// Fill out your copyright notice in the Description page of Project Settings.


#include "TripTicketWidget.h"
#include "Components/SizeBox.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Engine/Texture2D.h"

void UTripTicketWidget::InitializeTicketWidget(UTexture2D* Texture, float NewMaxTime)
{
	if(Texture && TicketImage)
	{
		TicketImage->SetBrushFromTexture(Texture);
	}
	MaxTime = NewMaxTime;
}

void UTripTicketWidget::ChangeProgressBarColor(FLinearColor Color)
{
	if(TicketTimeProgressBar)
	{
		TicketTimeProgressBar->SetFillColorAndOpacity(Color);
	}
}

void UTripTicketWidget::UpdateTexture(UTexture2D* Texture)
{
	if (Texture && TicketImage)
	{
		TicketImage->SetBrushFromTexture(Texture);
	}
}

void UTripTicketWidget::UpdateProgressBar(float Time)
{
	if (TicketTimeProgressBar)
	{
		TicketTimeProgressBar->SetPercent(Time / MaxTime);
	}
}

void UTripTicketWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}
