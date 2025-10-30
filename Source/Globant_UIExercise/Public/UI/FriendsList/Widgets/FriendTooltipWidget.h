// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Tooltip/TooltipWidget.h"
#include "FriendTooltipWidget.generated.h"

struct FFriendData;

/**
 * Friend-specific tooltip widget
 * Displays detailed friend information on hover
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendTooltipWidget : public UTooltipWidget
{
	GENERATED_BODY()

public:
	/** Set the friend data to display */
	UFUNCTION(BlueprintCallable, Category = "Friend Tooltip")
	void SetFriendTooltipData(const FFriendData& FriendData);

protected:
	/** Called when friend data is set - implement in BP to update UI */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Tooltip", meta = (DisplayName = "On Friend Tooltip Data Set"))
	void BP_OnFriendTooltipDataSet(const FFriendData& FriendData);
};