// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendTooltipWidget.h"

void UFriendTooltipWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	BP_OnTooltipShowing();
}

void UFriendTooltipWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UFriendTooltipWidget::SetFriendTooltipData(const FFriendData& FriendData)
{
	BP_OnFriendTooltipDataSet(FriendData);
}