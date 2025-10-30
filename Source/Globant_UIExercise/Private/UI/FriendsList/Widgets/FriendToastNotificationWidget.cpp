// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendToastNotificationWidget.h"
#include "UI/FriendsList/FriendsListTypes.h"

void UFriendToastNotificationWidget::SetFriendToastData(const FFriendData& FriendData, bool bConnected)
{
	// Notify Blueprint to update UI
	BP_OnFriendToastDataSet(FriendData, bConnected);
}