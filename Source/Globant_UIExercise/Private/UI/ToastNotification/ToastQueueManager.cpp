// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/ToastNotification/ToastQueueManager.h"
#include "UI/ToastNotification/ToastNotificationWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"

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

    // Create widget instance
    UToastNotificationWidget* ToastWidget = CreateWidget<UToastNotificationWidget>(World, ToastClass);
    if (!ToastWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("UToastQueueManager::CreateAndShowToast - Failed to create toast widget"));
        return nullptr;
    }

    // Show it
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

    // Add to viewport
    ToastWidget->AddToViewport(100);

    // Position toast
    if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(ToastWidget->Slot))
    {
        // Anchor to top-right
        CanvasSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f));
        CanvasSlot->SetAlignment(FVector2D(1.0f, 0.0f));

        // Calculate Y position based on stacked toasts
        float YPosition = StartYPosition;
        for (UToastNotificationWidget* ActiveToast : ActiveToasts)
        {
            if (ActiveToast)
            {
                YPosition += ActiveToast->GetToastHeight() + ToastSpacing;
            }
        }

        CanvasSlot->SetPosition(FVector2D(XOffset, YPosition));
    }

    // Add to active list
    ActiveToasts.Add(ToastWidget);

    // Show the toast (plays animation, starts timer)
    ToastWidget->ShowToast();

    UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::DisplayToast - Toast displayed (active: %d)"), ActiveToasts.Num());
}

void UToastQueueManager::OnToastLifetimeEnded(UToastNotificationWidget* ToastWidget)
{
    if (!ToastWidget)
    {
        return;
    }

    // Remove from active list
    ActiveToasts.Remove(ToastWidget);

    // Remove from viewport
    ToastWidget->RemoveFromParent();

    // Reposition remaining toasts
    RepositionToasts();

    // Process queue
    ProcessQueue();

    UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::OnToastLifetimeEnded - Toast removed (remaining: %d)"), ActiveToasts.Num());
}

void UToastQueueManager::RepositionToasts()
{
    float CurrentYPosition = StartYPosition;

    for (UToastNotificationWidget* ToastWidget : ActiveToasts)
    {
        if (!ToastWidget)
        {
            continue;
        }

        if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(ToastWidget->Slot))
        {
            CanvasSlot->SetPosition(FVector2D(XOffset, CurrentYPosition));
            CurrentYPosition += ToastWidget->GetToastHeight() + ToastSpacing;
        }
    }
}

void UToastQueueManager::ProcessQueue()
{
    if (ToastQueue.Num() > 0 && ActiveToasts.Num() < MaxVisibleToasts)
    {
        // Get next toast from queue
        UToastNotificationWidget* NextToast = ToastQueue[0];
        ToastQueue.RemoveAt(0);

        // Show it
        DisplayToast(NextToast);

        UE_LOG(LogTemp, Log, TEXT("UToastQueueManager::ProcessQueue - Processed queued toast (remaining: %d)"), ToastQueue.Num());
    }
}