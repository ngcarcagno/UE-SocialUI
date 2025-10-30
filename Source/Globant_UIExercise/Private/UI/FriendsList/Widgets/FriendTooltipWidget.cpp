// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendTooltipWidget.h"
#include "UI/FriendsList/FriendsListTypes.h"

void UFriendTooltipWidget::SetFriendTooltipData(const FFriendData& FriendData)
{
	// Notify Blueprint to update UI
	BP_OnFriendTooltipDataSet(FriendData);
}