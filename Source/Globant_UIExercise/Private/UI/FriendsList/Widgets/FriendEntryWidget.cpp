// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendEntryWidget.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "UI/FriendsList/Widgets/FriendTooltipWidget.h"
#include "Animation/WidgetAnimation.h"

void UFriendEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	EnsureTooltipCreated();
}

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

void UFriendEntryWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	
	// Cast and extract friend data
	if (UFriendDataObject* DataObject = Cast<UFriendDataObject>(ListItemObject))
	{
		CachedFriendData = DataObject->FriendData;
		
		if (TooltipWidgetInstance)
		{
			TooltipWidgetInstance->SetFriendTooltipData(CachedFriendData);
		}
		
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

float UFriendEntryWidget::GetAnimationDuration(UWidgetAnimation* Animation) const
{
	if (!Animation)
	{
		return 0.0f;
	}
	
	return Animation->GetEndTime();
}

void UFriendEntryWidget::EnsureTooltipCreated()
{
	if (TooltipWidgetInstance || !TooltipWidgetClass)
	{
		return;
	}
	
	TooltipWidgetInstance = CreateWidget<UFriendTooltipWidget>(this, TooltipWidgetClass);
	
	if (TooltipWidgetInstance)
	{
		TooltipWidgetInstance->SetFriendTooltipData(CachedFriendData);
		SetToolTip(TooltipWidgetInstance);
		
		UE_LOG(LogTemp, Log, TEXT("UFriendEntryWidget::EnsureTooltipCreated - Tooltip set using native system"));
	}
}