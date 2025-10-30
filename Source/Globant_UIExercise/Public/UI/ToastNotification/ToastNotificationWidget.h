// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ToastNotificationWidget.generated.h"

class UWidgetAnimation;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToastLifetimeEnded, UToastNotificationWidget*, ToastWidget);

/**
 * Base class for toast notification widgets
 * Handles animations and lifetime management
 * Derive from this class to create specific toast types
 */
UCLASS(Abstract, Blueprintable)
class GLOBANT_UIEXERCISE_API UToastNotificationWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Called when toast lifetime ends (for manager to handle removal) */
    UPROPERTY(BlueprintAssignable, Category = "Toast Notification")
    FOnToastLifetimeEnded OnToastLifetimeEnded;

    /** Show the toast (plays entry animation and starts lifetime timer) */
    UFUNCTION(BlueprintCallable, Category = "Toast Notification")
    void ShowToast();

    /** Hide the toast (plays exit animation) */
    UFUNCTION(BlueprintCallable, Category = "Toast Notification")
    void HideToast();

    /** Get the total height of this toast (for stacking calculations) */
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Toast Notification")
    float GetToastHeight() const;

protected:
    /** Duration the toast is visible before auto-hiding (seconds) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Notification|Settings", meta = (ClampMin = "0.5", ClampMax = "30.0"))
    float ToastDuration = 3.0f;

    /** Default toast height for stacking (can be overridden) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Notification|Settings", meta = (ClampMin = "10.0"))
    float ToastHeight = 100.0f;

    // Default animations - bind these in Blueprint with these exact names
    
    /** Entry animation (fade-in, slide-in, etc.) */
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> ToastEntryAnimation;

    /** Exit animation (fade-out, slide-out, etc.) */
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> ToastExitAnimation;

    virtual void NativeConstruct() override;

    /** Called when toast should display its entry animation */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", meta = (DisplayName = "On Toast Show"))
    void BP_OnToastShow();

    /** Called when toast should display its exit animation */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", meta = (DisplayName = "On Toast Hide"))
    void BP_OnToastHide();

    /** Called after exit animation completes */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", meta = (DisplayName = "On Toast Hidden"))
    void BP_OnToastHidden();

private:
    /** Timer handle for auto-hide */
    FTimerHandle LifetimeTimerHandle;

    /** Timer handle for exit animation */
    FTimerHandle ExitAnimationTimerHandle;

    /** Get animation duration safely */
    float GetAnimationDuration(UWidgetAnimation* Animation) const;

    /** Called when lifetime expires */
    UFUNCTION()
    void OnLifetimeExpired();

    /** Called when exit animation completes */
    UFUNCTION()
    void OnExitAnimationComplete();
};