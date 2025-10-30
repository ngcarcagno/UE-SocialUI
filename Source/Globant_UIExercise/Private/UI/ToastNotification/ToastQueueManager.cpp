// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/ToastNotification/ToastQueueManager.h"
#include "UI/ToastNotification/ToastNotificationWidget.h"

void UToastQueueManager::ShowToastWidget(UToastNotificationWidget* ToastWidget)
{
    if (!ToastWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("UToastQueueManager::ShowToastWidget - ToastWidget is null"));
        return;
    }

    // Check if we can show immediately
    if (ActiveToasts.Num() < MaxVisibleToasts)
    {
        DisplayToast(ToastWidget);
    }
    else
    {
        // Queue for later
        ToastQueue.Add(ToastWidget);
        UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::ShowToastWidget - Toast queued (queue size: %d)"), ToastQueue.Num());
    }
}

UToastNotificationWidget* UToastQueueManager::CreateAndShowToast(TSubclassOf<UToastNotificationWidget> ToastClass)
{
    if (!ToastClass)
    {
        UE_LOG(LogTemp, Error, TEXT("UToastQueueManager::CreateAndShowToast - ToastClass is null"));
        return nullptr;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("UToastQueueManager::CreateAndShowToast - World is null"));
        return nullptr;
    }

    UToastNotificationWidget* ToastWidget = CreateWidget<UToastNotificationWidget>(World, ToastClass);
    if (!ToastWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("UToastQueueManager::CreateAndShowToast - Failed to create toast widget"));
        return nullptr;
    }

    ShowToastWidget(ToastWidget);
    return ToastWidget;
}

void UToastQueueManager::DisplayToast(UToastNotificationWidget* ToastWidget)
{
    if (!ToastWidget)
    {
        return;
    }

    // Bind to lifetime ended event
    ToastWidget->OnToastLifetimeEnded.AddDynamic(this, &UToastQueueManager::OnToastLifetimeEnded);

    ActiveToasts.Insert(ToastWidget, 0);
    
    // Add to viewport
    ToastWidget->AddToViewport(100);
    ToastWidget->ShowToast(0.0f);
    
    UpdateToastOffsets();

    UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::DisplayToast - Toast displayed (active: %d)"), 
        ActiveToasts.Num());
}

void UToastQueueManager::OnToastLifetimeEnded(UToastNotificationWidget* ToastWidget)
{
    if (!ToastWidget)
    {
        return;
    }
    
    ActiveToasts.Remove(ToastWidget);
    ToastWidget->RemoveFromParent();

    // Update offsets for remaining toasts
    UpdateToastOffsets();
    
    ProcessQueue();

    UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::OnToastLifetimeEnded - Toast removed (remaining: %d)"), ActiveToasts.Num());
}

float UToastQueueManager::CalculateYOffset(int32 ToastIndex) const
{
    float YOffset = 0.0f;

    // Calculate cumulative offset based on all toasts above
    for (int32 i = 0; i < ToastIndex; ++i)
    {
        if (ActiveToasts.IsValidIndex(i) && ActiveToasts[i])
        {
            YOffset += ActiveToasts[i]->GetToastHeight() + ToastSpacing;
        }
    }

    return YOffset;
}

void UToastQueueManager::UpdateToastOffsets()
{
    // Skip index 0 (newest toast, already at Y=0)
    for (int32 i = 1; i < ActiveToasts.Num(); ++i)
    {
        if (UToastNotificationWidget* ToastWidget = ActiveToasts[i])
        {
            const float NewYOffset = CalculateYOffset(i);
            ToastWidget->UpdateYOffset(NewYOffset);
        }
    }
}

void UToastQueueManager::ProcessQueue()
{
    if (ToastQueue.Num() > 0 && ActiveToasts.Num() < MaxVisibleToasts)
    {
        UToastNotificationWidget* NextToast = ToastQueue[0];
        ToastQueue.RemoveAt(0);

        DisplayToast(NextToast);

        UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::ProcessQueue - Processed queued toast (remaining: %d)"), 
        ToastQueue.Num());
    }
}