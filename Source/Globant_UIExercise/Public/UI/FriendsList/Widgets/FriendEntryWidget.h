// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "FriendEntryWidget.generated.h"

class UWidgetAnimation;
class UTooltipManager;
class UFriendTooltipWidget;

/**
 * Widget entry for a single friend in the friends list
 * Implements IUserObjectListEntry for automatic ListView integration
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendEntryWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()

public:
	/** Get the current friend data */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Friend Entry")
	FFriendData GetFriendData() const { return CachedFriendData; }

	/** Play fade-in animation (called when added to list) */
	UFUNCTION(BlueprintCallable, Category = "Friend Entry|Animation")
	void PlayItemAddAnimation();

	/** Play fade-out animation (called before removal from list) */
	UFUNCTION(BlueprintCallable, Category = "Friend Entry|Animation")
	float PlayItemRemoveAnimation();  // Returns animation duration

	/** Set tooltip manager reference (called by parent widget) */
	UFUNCTION(BlueprintCallable, Category = "Friend Entry|Tooltip")
	void SetTooltipManager(UTooltipManager* Manager);

protected:
	/** Cached friend data for this entry */
	UPROPERTY(BlueprintReadOnly, Category = "Friend Entry")
	FFriendData CachedFriendData;
	
	/** Animation for adding item to list */
	UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ItemAddAnimation;

	/** Animation for removing item from list */
	UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ItemRemoveAnimation;

	/** Tooltip widget class to use */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Friend Entry|Tooltip")
	TSubclassOf<UFriendTooltipWidget> TooltipWidgetClass;

	// IUserObjectListEntry Interface
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	virtual void NativeOnItemSelectionChanged(bool bIsSelected) override;
	
	/** Called when friend data is updated - implement in BP to update UI */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Entry", meta = (DisplayName = "On Friend Data Updated"))
	void BP_OnFriendDataUpdated(const FFriendData& FriendData);
	
	// Hover events for tooltip
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	/** Called when mouse enters - implement in BP for custom hover effects */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Entry", meta = (DisplayName = "On Hover Enter"))
	void BP_OnHoverEnter();

	/** Called when mouse leaves - implement in BP for custom hover effects */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Entry", meta = (DisplayName = "On Hover Leave"))
	void BP_OnHoverLeave();

private:
	/** Tooltip manager reference */
	UPROPERTY()
	TObjectPtr<UTooltipManager> TooltipManager;

	/** Currently active tooltip */
	UPROPERTY()
	TObjectPtr<UFriendTooltipWidget> ActiveTooltip;

	/** Get animation duration safely */
	float GetAnimationDuration(UWidgetAnimation* Animation) const;

	/** Show tooltip for this friend */
	void ShowFriendTooltip();

	/** Hide tooltip */
	void HideFriendTooltip();
};