// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/ToastNotification/ToastNotificationWidget.h"
#include "Animation/WidgetAnimation.h"
#include "TimerManager.h"

void UToastNotificationWidget::NativeConstruct()
{
    Super::NativeConstruct();
}

void UToastNotificationWidget::ShowToast(float YOffset)
{
    // Play entry animation
    if (ToastEntryAnimation)
    {
        PlayAnimation(ToastEntryAnimation);
    }

    // Notify Blueprint with Y offset (designer positions widget)
    BP_OnToastShow(YOffset);

    // Start lifetime timer
    if (ToastDuration > 0.0f && GetWorld())
    {
        GetWorld()->GetTimerManager().SetTimer(
            LifetimeTimerHandle,
            this,
            &UToastNotificationWidget::OnLifetimeExpired,
            ToastDuration,
            false
        );
    }

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::ShowToast - Y offset: %f"), YOffset);
}

void UToastNotificationWidget::HideToast()
{
    // Clear lifetime timer
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(LifetimeTimerHandle);
    }

    // Play exit animation
    const float ExitDuration = GetAnimationDuration(ToastExitAnimation);
    
    if (ToastExitAnimation)
    {
        PlayAnimation(ToastExitAnimation);
    }

    BP_OnToastHide();

    // Schedule completion callback
    if (ExitDuration > 0.0f && GetWorld())
    {
        GetWorld()->GetTimerManager().SetTimer(
            ExitAnimationTimerHandle,
            this,
            &UToastNotificationWidget::OnExitAnimationComplete,
            ExitDuration,
            false
        );
    }
    else
    {
        OnExitAnimationComplete();
    }

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::HideToast - Toast hiding"));
}

void UToastNotificationWidget::UpdateYOffset(float NewYOffset)
{
    // Notify Blueprint to reposition (with smooth animation if desired)
    BP_OnYOffsetChanged(NewYOffset);
}

float UToastNotificationWidget::GetToastHeight() const
{
    return ToastHeight;
}

float UToastNotificationWidget::GetAnimationDuration(UWidgetAnimation* Animation) const
{
    return Animation ? Animation->GetEndTime() : 0.0f;
}

void UToastNotificationWidget::OnLifetimeExpired()
{
    HideToast();
}

void UToastNotificationWidget::OnExitAnimationComplete()
{
    OnToastLifetimeEnded.Broadcast(this);
    BP_OnToastHidden();

    UE_LOG(LogTemp, Verbose, TEXT("UToastNotificationWidget::OnExitAnimationComplete - Lifetime ended"));
}