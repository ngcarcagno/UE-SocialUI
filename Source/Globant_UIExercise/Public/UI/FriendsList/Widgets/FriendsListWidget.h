// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FriendsListWidget.generated.h"

class UFriendToastNotificationWidget;
class UFriendEntryWidget;
class UFriendsListViewModel;
class UListView;
class UFriendDataObject;
class UToastQueueManager;
struct FFriendData;

/**
 * Widget principal para mostrar la lista de amigos
 * Maneja amigos conectados y desconectados de manera separada
 * Implementa el modelo MVVM comunicándose solamente con el ViewModel
*/
UCLASS()
class GLOBANT_UIEXERCISE_API UFriendsListWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	
	UPROPERTY()
	TObjectPtr<UFriendsListViewModel> ViewModel;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UListView> ConnectedFriendsListView;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UListView> DisconnectedFriendsListView;

	/** Friend toast widget class */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Friends List|Toast Settings")
	TSubclassOf<UFriendToastNotificationWidget> FriendConnectedToastClass;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	/** Called AFTER an item is added */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friends List|Events", meta = (DisplayName = "On Item Added Animation"))
	void BP_OnItemAdded(UListView* TargetListView, UUserWidget* EntryWidget);

	/** Called BEFORE an item is removed */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friends List|Events", meta = (DisplayName = "On Item Removed Animation"))
	void BP_OnItemRemoved(UListView* TargetListView, UUserWidget* EntryWidget);
	
	/** Called when friend counts change */
	UFUNCTION(BlueprintImplementableEvent, Category = "Friends List|Events", 
		meta = (DisplayName = "On Friend Counts Updated"))
	void BP_OnFriendCountsUpdated(int32 ConnectedCount, int32 DisconnectedCount);

private:
	// References to global managers (not owned)
	UPROPERTY()
	TObjectPtr<UToastQueueManager> ToastQueueManagerRef;
	
	UPROPERTY()
	TMap<FString, TObjectPtr<UFriendDataObject>> ConnectedFriendsMap;

	UPROPERTY()
	TMap<FString, TObjectPtr<UFriendDataObject>> DisconnectedFriendsMap;

	// Active timers for animations
	TMap<FString, FTimerHandle> PendingRemovalTimers;

	UFUNCTION()
	void OnFriendConnectedEvent(const FFriendData& FriendData);

	UFUNCTION()
	void OnFriendDisconnectedEvent(const FFriendData& FriendData);

	/** Notify count changes */
	void NotifyFriendCountsChanged();

	/** Initial population of both lists */
	void PopulateFriendsLists();
	
	/** Moves friend between lists */
	void UpdateFriendInLists(const FFriendData& FriendData, bool bConnected);

	/** Add friend to list */
	void AddFriendToList(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, const FFriendData& FriendData);

	/** Remove friend from list*/
	void RemoveFriendFromList(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, const FFriendData& FriendData);

	/** Internal method to actually remove item after animation completes */
	void RemoveFriendFromListInternal(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, UFriendDataObject* DataObject, const FString& Key);

	/** Get unique key for friend (using nickname) */
	static FString GetFriendKey(const FFriendData& FriendData);

	/** Helper to get entry widget from list item */
	UUserWidget* GetEntryWidgetForItem(UListView* ListView, UObject* Item) const;
};