// Fill out your copyright notice in the Description page of Project Settings.


#include "TripCoinWidget.h"
#include "Components/TextBlock.h"

void UTripCoinWidget::UpdateScoreInWidget(int32 NewScore)
{
    if (Text_Score)
    {
        Text_Score->SetText(FText::AsNumber(NewScore));
    }
}

void UTripCoinWidget::UpdateTipMultiplierInWidget(int32 NewTipMultiplier)
{ 
    if (Text_TipMultiplier)
    {
        FText TipMultiplierText = FText::FromString("TIP x " + FString::FromInt(NewTipMultiplier));
        Text_TipMultiplier->SetText(TipMultiplierText);
    }
}
