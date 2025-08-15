// Fill out your copyright notice in the Description page of Project Settings.

#include "TripActionProgressWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/SizeBox.h"
#include "TripAction.h"

void UTripActionProgressWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	//Delete this if it is created without an attached actor
	if (!AttachedAction)
	{
		RemoveFromParent();
		return;
	}

	else
	{
		//Get the actor position with a y offset, scale it up and set this widget to be rendered there
		FVector2D ScreenPosition = FVector2D::ZeroVector;
		AActor* AttachedActor = Cast<AActor>(AttachedAction->GetOuter());

		if (AttachedActor)
		{
			FVector ActorPosition = AttachedActor->GetActorLocation() - FVector(0.0f, ActorYOffset, 0.0f);

			if (UGameplayStatics::ProjectWorldToScreen(GetOwningPlayer(), ActorPosition, ScreenPosition))
			{
				float Scale = UWidgetLayoutLibrary::GetViewportScale(this);
				ScreenPosition /= Scale;

				if (WidgetSizeBox)
				{
					WidgetSizeBox->SetRenderTranslation(ScreenPosition);
				}
			}
		}
	}
}
