// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "FriendEntryWidget.generated.h"

class UWidgetAnimation;
class UFriendTooltipWidget;
struct FFriendData;

/**
 * Friend entry widget for ListView
 * Uses native UMG tooltip system - much simpler and more robust!
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendEntryWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()

public:
	/** Play item add animation */
	UFUNCTION(BlueprintCallable, Category = "Friend Entry")
	void PlayItemAddAnimation();

	/** Play item remove animation and return duration */
	UFUNCTION(BlueprintCallable, Category = "Friend Entry")
	float PlayItemRemoveAnimation();

protected:
	/** Tooltip widget class to instantiate */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Friend Entry")
	TSubclassOf<UFriendTooltipWidget> TooltipWidgetClass;

	/** Item add animation */
	UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ItemAddAnimation;

	/** Item remove animation */
	UPROPERTY(BlueprintReadOnly, Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ItemRemoveAnimation;

	// IUserObjectListEntry interface
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	virtual void NativeOnItemSelectionChanged(bool bIsSelected) override;
	
	virtual void NativeConstruct() override;

	/** Called when friend data is updated */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friend Entry", meta = (DisplayName = "On Friend Data Updated"))
	void BP_OnFriendDataUpdated(const FFriendData& FriendData);

private:
	/** Cached friend data */
	FFriendData CachedFriendData;
	
	/** Tooltip widget instance (created once, reused) */
	UPROPERTY()
	TObjectPtr<UFriendTooltipWidget> TooltipWidgetInstance;

	/** Get animation duration */
	float GetAnimationDuration(UWidgetAnimation* Animation) const;
	
	/** Create tooltip widget if needed */
	void EnsureTooltipCreated();
};