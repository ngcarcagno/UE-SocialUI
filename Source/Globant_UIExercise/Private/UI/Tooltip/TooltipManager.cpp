// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Tooltip/TooltipManager.h"
#include "UI/Tooltip/TooltipWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Kismet/GameplayStatics.h"

void UTooltipManager::ShowTooltip(UTooltipWidget* TooltipWidget)
{
    if (!TooltipWidget)
    {
        UE_LOG(LogTemp, Warning, TEXT("UTooltipManager::ShowTooltip - TooltipWidget is null"));
        return;
    }

    const FVector2D MousePosition = GetMouseScreenPosition();
    ShowTooltipAtPosition(TooltipWidget, MousePosition);
}

void UTooltipManager::ShowTooltipAtPosition(UTooltipWidget* TooltipWidget, const FVector2D& ScreenPosition)
{
    if (!TooltipWidget)
    {
        UE_LOG(LogTemp, Warning, TEXT("UTooltipManager::ShowTooltipAtPosition - TooltipWidget is null"));
        return;
    }
    
    if (ActiveTooltip && ActiveTooltip != TooltipWidget)
    {
        HideTooltip();
    }
    
    ActiveTooltip = TooltipWidget;
    TooltipWidget->ShowTooltip(ScreenPosition);
}

void UTooltipManager::ShowTooltipAnchoredToWidget(UTooltipWidget* TooltipWidget, UWidget* TargetWidget, ETooltipAnchor AnchorPosition)
{
    if (!TooltipWidget || !TargetWidget)
    {
        UE_LOG(LogTemp, Warning, TEXT("UTooltipManager::ShowTooltipAnchoredToWidget - TooltipWidget or TargetWidget is null"));
        return;
    }
    
    if (ActiveTooltip && ActiveTooltip != TooltipWidget)
    {
        HideTooltip();
    }
    
    ActiveTooltip = TooltipWidget;
    TooltipWidget->ShowTooltipAnchoredToWidget(TargetWidget, AnchorPosition);
}

void UTooltipManager::HideTooltip()
{
    if (!ActiveTooltip)
    {
        return;
    }
    
    ActiveTooltip->HideTooltip();
    ActiveTooltip = nullptr;
}

UTooltipWidget* UTooltipManager::CreateAndShowTooltip(TSubclassOf<UTooltipWidget> TooltipClass)
{
    const FVector2D MousePosition = GetMouseScreenPosition();
    return CreateAndShowTooltipAtPosition(TooltipClass, MousePosition);
}

UTooltipWidget* UTooltipManager::CreateAndShowTooltipAtPosition(TSubclassOf<UTooltipWidget> TooltipClass, const FVector2D& ScreenPosition)
{
    if (!TooltipClass)
    {
        UE_LOG(LogTemp, Error, TEXT("UTooltipManager::CreateAndShowTooltipAtPosition - TooltipClass is null"));
        return nullptr;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("UTooltipManager::CreateAndShowTooltipAtPosition - World is null"));
        return nullptr;
    }
    
    UTooltipWidget* TooltipWidget = CreateWidget<UTooltipWidget>(World, TooltipClass);
    if (!TooltipWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("UTooltipManager::CreateAndShowTooltipAtPosition - Failed to create tooltip widget"));
        return nullptr;
    }
    
    ShowTooltipAtPosition(TooltipWidget, ScreenPosition);
    return TooltipWidget;
}

bool UTooltipManager::IsTooltipActive() const
{
    return ActiveTooltip != nullptr && ActiveTooltip->IsTooltipVisible();
}

FVector2D UTooltipManager::GetMouseScreenPosition() const
{
    const UWorld* World = GetWorld();
    if (!World)
    {
        return FVector2D::ZeroVector;
    }

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC)
    {
        return FVector2D::ZeroVector;
    }
    
    FVector2D MousePosition;
    UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC,MousePosition.X, MousePosition.Y);
    
    return MousePosition;
}