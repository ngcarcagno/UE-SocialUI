// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TooltipWidget.h"
#include "UObject/Object.h"
#include "TooltipManager.generated.h"

class UTooltipWidget;

/**
 * Manages tooltips globally
 * Ensures only one tooltip is shown at a time
 * Handles positioning and lifecycle
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UTooltipManager : public UObject
{
	GENERATED_BODY()

public:
	/** Show a tooltip widget at mouse position */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	void ShowTooltip(UTooltipWidget* TooltipWidget);

	/** Show tooltip at specific screen position */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	void ShowTooltipAtPosition(UTooltipWidget* TooltipWidget, const FVector2D& ScreenPosition);

	/** Show tooltip anchored to a widget */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	void ShowTooltipAnchoredToWidget(UTooltipWidget* TooltipWidget, UWidget* TargetWidget, ETooltipAnchor AnchorPosition = ETooltipAnchor::Right);

	/** Hide the currently active tooltip */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	void HideTooltip();

	/** Create and show a tooltip from class */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	UTooltipWidget* CreateAndShowTooltip(TSubclassOf<UTooltipWidget> TooltipClass);

	/** Create and show tooltip at specific position */
	UFUNCTION(BlueprintCallable, Category = "Tooltip Manager")
	UTooltipWidget* CreateAndShowTooltipAtPosition(TSubclassOf<UTooltipWidget> TooltipClass, const FVector2D& ScreenPosition);

	/** Check if a tooltip is currently active */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Tooltip Manager")
	bool IsTooltipActive() const;

	/** Get the currently active tooltip */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Tooltip Manager")
	UTooltipWidget* GetActiveTooltip() const { return ActiveTooltip; }

private:
	/** Currently active tooltip */
	UPROPERTY()
	TObjectPtr<UTooltipWidget> ActiveTooltip;

	/** Get mouse position in screen space */
	FVector2D GetMouseScreenPosition() const;
};