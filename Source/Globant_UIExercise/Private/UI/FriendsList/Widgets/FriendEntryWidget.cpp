// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendEntryWidget.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "UI/FriendsList/Widgets/FriendTooltipWidget.h"
#include "UI/Tooltip/TooltipManager.h"
#include "Animation/WidgetAnimation.h"
#include "UI/System/GameUIManagerSubsystem.h"

void UFriendEntryWidget::PlayItemAddAnimation()
{
	if (ItemAddAnimation)
	{
		PlayAnimation(ItemAddAnimation);
	}
}

float UFriendEntryWidget::PlayItemRemoveAnimation()
{
	const float Duration = GetAnimationDuration(ItemRemoveAnimation);
	
	if (ItemRemoveAnimation)
	{
		PlayAnimation(ItemRemoveAnimation);
	}
	
	return Duration;
}

void UFriendEntryWidget::SetTooltipManager(UTooltipManager* Manager)
{
	TooltipManager = Manager;
}

void UFriendEntryWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	
	// Cast and extract friend data
	if (UFriendDataObject* DataObject = Cast<UFriendDataObject>(ListItemObject))
	{
		CachedFriendData = DataObject->FriendData;
		BP_OnFriendDataUpdated(CachedFriendData);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendEntryWidget::NativeOnListItemObjectSet - Invalid ListItemObject type"));
	}
}

void UFriendEntryWidget::NativeOnItemSelectionChanged(bool bIsSelected)
{
	IUserObjectListEntry::NativeOnItemSelectionChanged(bIsSelected);
}

void UFriendEntryWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	
	// Show tooltip
	ShowFriendTooltip();
	
	// Call Blueprint event
	BP_OnHoverEnter();
}

void UFriendEntryWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	
	// Hide tooltip
	HideFriendTooltip();
	
	// Call Blueprint event
	BP_OnHoverLeave();
}

float UFriendEntryWidget::GetAnimationDuration(UWidgetAnimation* Animation) const
{
	if (!Animation)
	{
		return 0.0f;
	}
	
	return Animation->GetEndTime();
}

void UFriendEntryWidget::ShowFriendTooltip()
{
	if (!TooltipManager)
	{
		if (const UGameInstance* GameInstance = GetGameInstance())
		{
			if (const UGameUIManagerSubsystem* UIManagerSubsystem = GameInstance->GetSubsystem<UGameUIManagerSubsystem>())
			{
				TooltipManager = UIManagerSubsystem->GetTooltipManager();
			}
		}
	}
    
	if (!TooltipManager || !TooltipWidgetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendEntryWidget::ShowFriendTooltip - TooltipManager or TooltipWidgetClass is null"));
		return;
	}
    
	// Create or reuse tooltip
	if (!ActiveTooltip || !ActiveTooltip->IsInViewport())
	{
		ActiveTooltip = Cast<UFriendTooltipWidget>(
			TooltipManager->CreateAndShowTooltipAtPosition(TooltipWidgetClass, FVector2D::ZeroVector)
		);
	}

	// Set friend data
	if (ActiveTooltip)
	{
		ActiveTooltip->SetFriendTooltipData(CachedFriendData);
        
		// ✅ MOSTRAR ANCLADO AL WIDGET (no al mouse)
		TooltipManager->ShowTooltipAnchoredToWidget(ActiveTooltip, this, ETooltipAnchor::Bottom);
	}

	UE_LOG(LogTemp, Verbose, TEXT("UFriendEntryWidget::ShowFriendTooltip - Showing anchored tooltip for %s"), 
		*CachedFriendData.Nickname.ToString());
}

void UFriendEntryWidget::HideFriendTooltip()
{
	if (!TooltipManager)
	{
		return;
	}

	TooltipManager->HideTooltip();

	UE_LOG(LogTemp, Verbose, TEXT("UFriendEntryWidget::HideFriendTooltip - Hiding tooltip"));
}