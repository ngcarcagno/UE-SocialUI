// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Tooltip/TooltipWidget.h"
#include "Animation/WidgetAnimation.h"
#include "TimerManager.h"

void UTooltipWidget::NativeConstruct()
{
    Super::NativeConstruct();
    
    SetVisibility(ESlateVisibility::Collapsed);
    bIsVisible = false;
}

void UTooltipWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    
    // Update position if anchored to widget and visible
    if (bIsVisible && PositionMode == ETooltipPositionMode::AnchoredToWidget && AnchorTargetWidget.IsValid())
    {
        UpdateTooltipPosition();
    }
}

void UTooltipWidget::ShowTooltip(const FVector2D& ScreenPosition)
{
    // Clear any pending timer
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ShowDelayTimerHandle);
    }

    // Set mode and position
    PositionMode = ETooltipPositionMode::FollowMouse;
    FixedScreenPosition = ScreenPosition + PositionOffset;
    AnchorTargetWidget.Reset();

    // If already visible, just update position
    if (bIsVisible)
    {
        SetPositionInViewport(FixedScreenPosition);
        return;
    }

    // Add to viewport
    if (!IsInViewport())
    {
        AddToViewport(TooltipZOrder);
        SetPositionInViewport(FixedScreenPosition);
    }

    // Schedule show after delay
    if (ShowDelay > 0.0f)
    {
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().SetTimer(
                ShowDelayTimerHandle,
                this,
                &UTooltipWidget::ShowTooltipInternal,
                ShowDelay,
                false
            );
        }
    }
    else
    {
        ShowTooltipInternal();
    }
}

void UTooltipWidget::ShowTooltipAnchoredToWidget(UWidget* TargetWidget, ETooltipAnchor AnchorPosition)
{
    if (!TargetWidget)
    {
        UE_LOG(LogTemp, Warning, TEXT("UTooltipWidget::ShowTooltipAnchoredToWidget - TargetWidget is null"));
        return;
    }

    // Clear any pending timer
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ShowDelayTimerHandle);
    }

    // Set mode and target
    PositionMode = ETooltipPositionMode::AnchoredToWidget;
    AnchorTargetWidget = TargetWidget;
    CurrentAnchorPosition = AnchorPosition;

    // Calculate initial position
    const FVector2D AnchoredPosition = CalculateAnchoredPosition();

    // If already visible, just update position
    if (bIsVisible)
    {
        SetPositionInViewport(AnchoredPosition);
        return;
    }

    // Add to viewport
    if (!IsInViewport())
    {
        AddToViewport(TooltipZOrder);
        SetPositionInViewport(AnchoredPosition);
    }

    // Schedule show after delay
    if (ShowDelay > 0.0f)
    {
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().SetTimer(
                ShowDelayTimerHandle,
                this,
                &UTooltipWidget::ShowTooltipInternal,
                ShowDelay,
                false
            );
        }
    }
    else
    {
        ShowTooltipInternal();
    }

    UE_LOG(LogTemp, Verbose, TEXT("UTooltipWidget::ShowTooltipAnchoredToWidget - Anchored to widget at %s"), 
        *AnchoredPosition.ToString());
}

void UTooltipWidget::HideTooltip()
{
    // Cancel timer
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ShowDelayTimerHandle);
    }

    if (!bIsVisible)
    {
        return;
    }

    // Play hide animation
    if (TooltipHideAnimation)
    {
        PlayAnimation(TooltipHideAnimation);
    }

    BP_OnTooltipHide();

    const float HideDuration = GetAnimationDuration(TooltipHideAnimation);
    
    if (HideDuration > 0.0f)
    {
        if (UWorld* World = GetWorld())
        {
            FTimerHandle HideTimerHandle;
            World->GetTimerManager().SetTimer(
                HideTimerHandle,
                [this]()
                {
                    SetVisibility(ESlateVisibility::Collapsed);
                    bIsVisible = false;
                    AnchorTargetWidget.Reset();
                    RemoveFromParent();
                },
                HideDuration,
                false
            );
        }
    }
    else
    {
        SetVisibility(ESlateVisibility::Collapsed);
        bIsVisible = false;
        AnchorTargetWidget.Reset();
        RemoveFromParent();
    }
}

void UTooltipWidget::ShowTooltipInternal()
{
    SetVisibility(ESlateVisibility::HitTestInvisible);
    bIsVisible = true;

    if (TooltipShowAnimation)
    {
        PlayAnimation(TooltipShowAnimation);
    }

    BP_OnTooltipShow();

    UE_LOG(LogTemp, Verbose, TEXT("UTooltipWidget::ShowTooltipInternal - Tooltip shown"));
}

FVector2D UTooltipWidget::CalculateAnchoredPosition() const
{
    if (!AnchorTargetWidget.IsValid())
    {
        return FVector2D::ZeroVector;
    }

    // Get target widget geometry in viewport space
    FGeometry TargetGeometry = AnchorTargetWidget->GetCachedGeometry();
    FVector2D TargetPixelPosition = TargetGeometry.GetAbsolutePosition();
    FVector2D TargetSize = TargetGeometry.GetAbsoluteSize();

    // Calculate anchor position based on anchor type
    FVector2D AnchorPosition;

    switch (CurrentAnchorPosition)
    {
        case ETooltipAnchor::Top:
            AnchorPosition = TargetPixelPosition + FVector2D(TargetSize.X * 0.5f, 0.0f);
            AnchorPosition.Y -= PositionOffset.Y;
            break;

        case ETooltipAnchor::Bottom:
            AnchorPosition = TargetPixelPosition + FVector2D(TargetSize.X * 0.5f, TargetSize.Y);
            AnchorPosition.Y += PositionOffset.Y;
            break;

        case ETooltipAnchor::Right:
            AnchorPosition = TargetPixelPosition + FVector2D(TargetSize.X, TargetSize.Y * 0.5f);
            AnchorPosition.X += PositionOffset.X;
            break;

        case ETooltipAnchor::Left:
            AnchorPosition = TargetPixelPosition + FVector2D(0.0f, TargetSize.Y * 0.5f);
            AnchorPosition.X -= PositionOffset.X;
            break;

        case ETooltipAnchor::TopRight:
            AnchorPosition = TargetPixelPosition + FVector2D(TargetSize.X, 0.0f);
            AnchorPosition += PositionOffset;
            break;

        case ETooltipAnchor::BottomRight:
            AnchorPosition = TargetPixelPosition + TargetSize;
            AnchorPosition += PositionOffset;
            break;

        default:
            AnchorPosition = TargetPixelPosition + PositionOffset;
            break;
    }

    return AnchorPosition;
}

void UTooltipWidget::UpdateTooltipPosition()
{
    if (!AnchorTargetWidget.IsValid())
    {
        return;
    }

    const FVector2D NewPosition = CalculateAnchoredPosition();
    SetPositionInViewport(NewPosition);
}

float UTooltipWidget::GetAnimationDuration(UWidgetAnimation* Animation) const
{
    if (!Animation)
    {
        return 0.0f;
    }
    
    return Animation->GetEndTime();
}