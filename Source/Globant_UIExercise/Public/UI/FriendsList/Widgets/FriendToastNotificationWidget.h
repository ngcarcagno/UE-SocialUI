// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/ToastNotification/ToastNotificationWidget.h"
#include "FriendToastNotificationWidget.generated.h"

struct FFriendData;

/**
 * Friend-specific toast notification
 * Displays when friends connect/disconnect
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendToastNotificationWidget : public UToastNotificationWidget
{
	GENERATED_BODY()

public:
	/** Set the friend data and connection status */
	UFUNCTION(BlueprintCallable, Category = "Friend Toast")
	void SetFriendToastData(const FFriendData& FriendData, bool bConnected);

protected:
	/** Called when friend data is set - implement in BP to update UI */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Toast", meta = (DisplayName = "On Friend Toast Data Set"))
	void BP_OnFriendToastDataSet(const FFriendData& FriendData, bool bConnected);
};