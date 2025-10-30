// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FriendTooltipWidget.generated.h"

struct FFriendData;

/**
 * Friend tooltip widget - Uses native UMG tooltip system
 * This widget is automatically positioned and managed by Unreal's tooltip system
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendTooltipWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Set friend data to display in tooltip */
	UFUNCTION(BlueprintCallable, Category = "Friend Tooltip")
	void SetFriendTooltipData(const FFriendData& FriendData);

protected:
	/** Called when tooltip data is set - implement in Blueprint to update UI */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Tooltip", meta = (DisplayName = "On Friend Tooltip Data Set"))
	void BP_OnFriendTooltipDataSet(const FFriendData& FriendData);
		
	/** Called when tooltip is about to show - use for entry animations */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Tooltip", meta = (DisplayName = "On Tooltip Showing"))
	void BP_OnTooltipShowing();
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
};