// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ToastNotificationWidget.generated.h"

class UWidgetAnimation;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToastLifetimeEnded, UToastNotificationWidget*, ToastWidget);

/**
 * Base class for toast notification widgets
 * Designer controls positioning/animations - manager only provides Y offset
 */
UCLASS(Abstract, Blueprintable)
class GLOBANT_UIEXERCISE_API UToastNotificationWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category = "Toast Notification")
    FOnToastLifetimeEnded OnToastLifetimeEnded;
    
    UFUNCTION(BlueprintCallable, Category = "Toast Notification")
    void ShowToast(float YOffset);

    UFUNCTION(BlueprintCallable, Category = "Toast Notification")
    void HideToast();

    /** Update Y offset (for smooth repositioning when toasts above disappear) */
    UFUNCTION(BlueprintCallable, Category = "Toast Notification")
    void UpdateYOffset(float NewYOffset);

    /** Get toast height for stacking */
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Toast Notification")
    float GetToastHeight() const;

protected:
    /** Duration before auto-hide */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Notification|Settings")
    float ToastDuration = 3.0f;

    /** Toast height for stacking */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toast Notification|Settings")
    float ToastHeight = 100.0f;
    
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> ToastEntryAnimation;
    
    UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
    TObjectPtr<UWidgetAnimation> ToastExitAnimation;

    virtual void NativeConstruct() override;

    /** Called when toast shows - implement positioning here based on YOffset */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", 
        meta = (DisplayName = "On Toast Show"))
    void BP_OnToastShow(float YOffset);

    /** Called when Y offset changes - implement smooth repositioning */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", 
        meta = (DisplayName = "On Y Offset Changed"))
    void BP_OnYOffsetChanged(float NewYOffset);

    /** Called when toast hides */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", 
        meta = (DisplayName = "On Toast Hide"))
    void BP_OnToastHide();

    /** Called after exit animation completes */
    UFUNCTION(BlueprintImplementableEvent, Category = "Toast Notification", 
        meta = (DisplayName = "On Toast Hidden"))
    void BP_OnToastHidden();

private:
    FTimerHandle LifetimeTimerHandle;
    FTimerHandle ExitAnimationTimerHandle;

    float GetAnimationDuration(UWidgetAnimation* Animation) const;

    UFUNCTION()
    void OnLifetimeExpired();

    UFUNCTION()
    void OnExitAnimationComplete();
};