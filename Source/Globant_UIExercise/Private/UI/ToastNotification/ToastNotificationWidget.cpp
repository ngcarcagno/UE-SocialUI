// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/ToastNotification/ToastNotificationWidget.h"
#include "Animation/WidgetAnimation.h"
#include "TimerManager.h"

void UToastNotificationWidget::NativeConstruct()
{
    Super::NativeConstruct();
}

void UToastNotificationWidget::ShowToast()
{
    // Play entry animation
    if (ToastEntryAnimation)
    {
        PlayAnimation(ToastEntryAnimation);
    }

    // Call Blueprint event
    BP_OnToastShow();

    // Start lifetime timer
    if (ToastDuration > 0.0f)
    {
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().SetTimer(
                LifetimeTimerHandle,
                this,
                &UToastNotificationWidget::OnLifetimeExpired,
                ToastDuration,
                false
            );
        }
    }

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::ShowToast - Toast shown"));
}

void UToastNotificationWidget::HideToast()
{
    // Clear lifetime timer if still active
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(LifetimeTimerHandle);
    }

    // Play exit animation
    const float ExitDuration = GetAnimationDuration(ToastExitAnimation);
    
    if (ToastExitAnimation)
    {
        PlayAnimation(ToastExitAnimation);
    }

    // Call Blueprint event
    BP_OnToastHide();

    // Schedule completion callback after animation
    if (ExitDuration > 0.0f)
    {
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().SetTimer(
                ExitAnimationTimerHandle,
                this,
                &UToastNotificationWidget::OnExitAnimationComplete,
                ExitDuration,
                false
            );
        }
    }
    else
    {
        // No animation, complete immediately
        OnExitAnimationComplete();
    }

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::HideToast - Toast hiding"));
}

float UToastNotificationWidget::GetToastHeight() const
{
    return ToastHeight;
}

float UToastNotificationWidget::GetAnimationDuration(UWidgetAnimation* Animation) const
{
    if (!Animation)
    {
        return 0.0f;
    }
    
    return Animation->GetEndTime();
}

void UToastNotificationWidget::OnLifetimeExpired()
{
    HideToast();
}

void UToastNotificationWidget::OnExitAnimationComplete()
{
    // Notify manager that this toast is done
    OnToastLifetimeEnded.Broadcast(this);

    // Call Blueprint event
    BP_OnToastHidden();

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::OnExitAnimationComplete - Toast lifetime ended"));
}