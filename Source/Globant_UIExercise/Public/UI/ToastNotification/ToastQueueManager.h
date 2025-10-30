// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ToastQueueManager.generated.h"

class UToastNotificationWidget;

/**
 * Manages a queue of toast notifications
 * Generic - works with any UToastNotificationWidget derived class
 * Handles stacking, positioning, and queuing
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UToastQueueManager : public UObject
{
    GENERATED_BODY()

public:
    /** Show a toast notification widget (queues if max reached) */
    UFUNCTION(BlueprintCallable, Category = "Toast Queue")
    void ShowToastWidget(UToastNotificationWidget* ToastWidget);

    /** Create and show a toast from class */
    UFUNCTION(BlueprintCallable, Category = "Toast Queue")
    UToastNotificationWidget* CreateAndShowToast(TSubclassOf<UToastNotificationWidget> ToastClass);

protected:
    /** Maximum toasts visible at once */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Queue|Settings", meta = (ClampMin = "1", ClampMax = "10"))
    int32 MaxVisibleToasts = 3;

    /** Vertical spacing between toasts (pixels) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Queue|Settings")
    float ToastSpacing = 10.0f;

    /** Starting Y position for first toast (from top of screen) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Queue|Settings")
    float StartYPosition = 100.0f;

    /** X position for toasts (from right edge, negative value) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Queue|Settings")
    float XOffset = -20.0f;

private:
    /** Currently visible toasts */
    UPROPERTY()
    TArray<TObjectPtr<UToastNotificationWidget>> ActiveToasts;

    /** Queued toasts waiting to be shown */
    UPROPERTY()
    TArray<TObjectPtr<UToastNotificationWidget>> ToastQueue;

    /** Actually show a toast widget */
    void DisplayToast(UToastNotificationWidget* ToastWidget);

    /** Remove toast from active list */
    UFUNCTION()
    void OnToastLifetimeEnded(UToastNotificationWidget* ToastWidget);

    /** Reposition all active toasts */
    void RepositionToasts();

    /** Process next toast in queue */
    void ProcessQueue();
};