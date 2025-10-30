// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TooltipWidget.generated.h"

class UWidgetAnimation;

/**
 * Tooltip positioning mode
 */
UENUM(BlueprintType)
enum class ETooltipPositionMode : uint8
{
    /** Follow mouse cursor position */
    FollowMouse,
    
    /** Anchor to a specific widget */
    AnchoredToWidget
};

/**
 * Tooltip anchor position relative to target widget
 */
UENUM(BlueprintType)
enum class ETooltipAnchor : uint8
{
    /** Above the widget, centered */
    Top,
    
    /** Below the widget, centered */
    Bottom,
    
    /** Right of the widget, centered vertically */
    Right,
    
    /** Left of the widget, centered vertically */
    Left,
    
    /** Top-right corner */
    TopRight,
    
    /** Bottom-right corner */
    BottomRight
};

/**
 * Base class for tooltip widgets
 * Handles show/hide animations and positioning
 * Derive from this class to create specific tooltip types
 */
UCLASS(Abstract, Blueprintable)
class GLOBANT_UIEXERCISE_API UTooltipWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Show tooltip at mouse position */
    UFUNCTION(BlueprintCallable, Category = "Tooltip")
    void ShowTooltip(const FVector2D& ScreenPosition);

    /** Show tooltip anchored to a widget */
    UFUNCTION(BlueprintCallable, Category = "Tooltip")
    void ShowTooltipAnchoredToWidget(UWidget* TargetWidget, ETooltipAnchor AnchorPosition = ETooltipAnchor::Right);

    /** Hide the tooltip */
    UFUNCTION(BlueprintCallable, Category = "Tooltip")
    void HideTooltip();

    /** Check if tooltip is currently visible */
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Tooltip")
    bool IsTooltipVisible() const { return bIsVisible; }

protected:
    /** Offset from cursor/anchor position (in pixels) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tooltip|Settings")
    FVector2D PositionOffset = FVector2D(15.0f, 15.0f);

    /** Delay before showing tooltip (seconds) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tooltip|Settings", meta = (ClampMin = "0.0", ClampMax = "5.0"))
    float ShowDelay = 0.5f;

    /** Z-order for tooltip */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tooltip|Settings")
    int32 TooltipZOrder = 200;

    /** Positioning mode */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tooltip|Settings")
    ETooltipPositionMode PositionMode = ETooltipPositionMode::AnchoredToWidget;

    /** Entry animation */
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> TooltipShowAnimation;

    /** Exit animation */
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> TooltipHideAnimation;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    /** Called when tooltip shows */
    UFUNCTION(BlueprintImplementableEvent, Category = "Tooltip", meta = (DisplayName = "On Tooltip Show"))
    void BP_OnTooltipShow();

    /** Called when tooltip hides */
    UFUNCTION(BlueprintImplementableEvent, Category = "Tooltip", meta = (DisplayName = "On Tooltip Hide"))
    void BP_OnTooltipHide();

private:
    /** Timer handle for show delay */
    FTimerHandle ShowDelayTimerHandle;

    /** Is tooltip currently visible */
    bool bIsVisible = false;

    /** Target widget to anchor to (if using AnchoredToWidget mode) */
    UPROPERTY()
    TWeakObjectPtr<UWidget> AnchorTargetWidget;

    /** Anchor position relative to target */
    ETooltipAnchor CurrentAnchorPosition;

    /** Fixed screen position (if using FollowMouse mode) */
    FVector2D FixedScreenPosition;

    /** Actually show the tooltip */
    void ShowTooltipInternal();

    /** Calculate position based on anchor */
    FVector2D CalculateAnchoredPosition() const;

    /** Get animation duration */
    float GetAnimationDuration(UWidgetAnimation* Animation) const;

    /** Update tooltip position (for anchored mode) */
    void UpdateTooltipPosition();
};