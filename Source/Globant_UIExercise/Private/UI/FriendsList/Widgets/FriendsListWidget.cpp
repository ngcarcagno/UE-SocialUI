// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/FriendsList/Widgets/FriendsListWidget.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "UI/FriendsList/ViewModels/FriendsListViewModel.h"
#include "UI/FriendsList/Services/FriendsService.h"
#include "UI/FriendsList/Widgets/FriendEntryWidget.h"
#include "UI/FriendsList/Widgets/FriendToastNotificationWidget.h"
#include "UI/System/GameUIManagerSubsystem.h"
#include "UI/ToastNotification/ToastQueueManager.h"
#include "UI/Tooltip/TooltipManager.h"
#include "Components/ListView.h"

void UFriendsListWidget::NativeConstruct()
{
	Super::NativeConstruct();

	const UGameInstance* GameInstance = GetGameInstance();
	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - Invalid GameInstance"));
		return;
	}

	UGameUIManagerSubsystem* UIManagerSubsystem = GameInstance->GetSubsystem<UGameUIManagerSubsystem>();
	if (!UIManagerSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - UIManagerSubsystem not found"));
		return;
	}

	UFriendsService* FriendsService = UIManagerSubsystem->GetFriendsService();
	if (!FriendsService)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - FriendsService not found"));
		return;
	}
	
	if (!ConnectedFriendsListView || !DisconnectedFriendsListView)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - Required ListView widgets not bound"));
		return;
	}
	
	ViewModel = NewObject<UFriendsListViewModel>(this);
	ViewModel->Initialize(FriendsService);
	
	ViewModel->OnFriendConnected.AddDynamic(this, &UFriendsListWidget::OnFriendConnectedEvent);
	ViewModel->OnFriendDisconnected.AddDynamic(this, &UFriendsListWidget::OnFriendDisconnectedEvent);
	
	ToastQueueManagerRef = UIManagerSubsystem->GetToastQueueManager();
	TooltipManagerRef = UIManagerSubsystem->GetTooltipManager();

	if (!ToastQueueManagerRef)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - ToastQueueManager not found in subsystem"));
	}

	if (!TooltipManagerRef)
	{
		UE_LOG(LogTemp, Error, TEXT("UFriendsListWidget::NativeConstruct - TooltipManager not found in subsystem"));
	}
	
	PopulateFriendsLists();
		
	UE_LOG(LogTemp, Log, TEXT("UFriendsListWidget::NativeConstruct - Successfully initialized"));
}

void UFriendsListWidget::NativeDestruct()
{
	if (ViewModel)
	{
		ViewModel->OnFriendConnected.RemoveDynamic(this, &UFriendsListWidget::OnFriendConnectedEvent);
		ViewModel->OnFriendDisconnected.RemoveDynamic(this, &UFriendsListWidget::OnFriendDisconnectedEvent);
	}
	
	// ✅ No need to hide tooltip - subsystem will handle cleanup
	// TooltipManagerRef is not owned by this widget
	
	// Clear timers
	if (const UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		for (TPair<FString, FTimerHandle>& Pair : PendingRemovalTimers)
		{
			TimerManager.ClearTimer(Pair.Value);
		}
	}
	PendingRemovalTimers.Empty();
	
	// Clear maps
	ConnectedFriendsMap.Empty();
	DisconnectedFriendsMap.Empty();
	
	// Clear manager references (not owned by this widget)
	ToastQueueManagerRef = nullptr;
	TooltipManagerRef = nullptr;
	
	Super::NativeDestruct();
}

void UFriendsListWidget::OnFriendConnectedEvent(const FFriendData& FriendData)
{
	UpdateFriendInLists(FriendData, true);

	// Create and show friend toast
	if (ToastQueueManagerRef && FriendConnectedToastClass)
	{
		UFriendToastNotificationWidget* FriendToast = Cast<UFriendToastNotificationWidget>(
			ToastQueueManagerRef->CreateAndShowToast(FriendConnectedToastClass)
		);
		
		if (FriendToast)
		{
			FriendToast->SetFriendToastData(FriendData, true);
		}
	}
		
	UE_LOG(LogTemp, Log, TEXT("UFriendsListWidget::OnFriendConnectedEvent - %s connected"), 
		*FriendData.Nickname.ToString());
}

void UFriendsListWidget::OnFriendDisconnectedEvent(const FFriendData& FriendData)
{
	UpdateFriendInLists(FriendData, false);
	
	UE_LOG(LogTemp, Log, TEXT("UFriendsListWidget::OnFriendDisconnectedEvent - %s disconnected"), 
		*FriendData.Nickname.ToString());
}

void UFriendsListWidget::PopulateFriendsLists()
{
	if (!ViewModel)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendsListWidget::PopulateFriendsLists - ViewModel is null"));
		return;
	}
	
	// Clear lists and maps
	ConnectedFriendsListView->ClearListItems();
	DisconnectedFriendsListView->ClearListItems();
	ConnectedFriendsMap.Empty();
	DisconnectedFriendsMap.Empty();
	
	// Get data from ViewModel
	const TArray<FFriendData> ConnectedFriends = ViewModel->GetConnectedFriends();
	const TArray<FFriendData> DisconnectedFriends = ViewModel->GetDisconnectedFriends();
	
	// Populate connected friends
	for (const FFriendData& Friend : ConnectedFriends)
	{
		AddFriendToList(ConnectedFriendsListView, ConnectedFriendsMap, Friend);
	}
	
	// Populate disconnected friends
	for (const FFriendData& Friend : DisconnectedFriends)
	{
		AddFriendToList(DisconnectedFriendsListView, DisconnectedFriendsMap, Friend);
	}
	
	UE_LOG(LogTemp, Log, TEXT("UFriendsListWidget::PopulateFriendsLists - Populated %d connected, %d disconnected"), 
		ConnectedFriends.Num(), DisconnectedFriends.Num());
}

void UFriendsListWidget::UpdateFriendInLists(const FFriendData& FriendData, bool bConnected)
{
	if (!ConnectedFriendsListView || !DisconnectedFriendsListView)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendsListWidget::UpdateFriendInLists - ListView widgets are null"));
		return;
	}
	
	if (bConnected)
	{
		RemoveFriendFromList(DisconnectedFriendsListView, DisconnectedFriendsMap, FriendData);
		AddFriendToList(ConnectedFriendsListView, ConnectedFriendsMap, FriendData);
	}
	else
	{
		RemoveFriendFromList(ConnectedFriendsListView, ConnectedFriendsMap, FriendData);
		AddFriendToList(DisconnectedFriendsListView, DisconnectedFriendsMap, FriendData);
	}
}

void UFriendsListWidget::AddFriendToList(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, const FFriendData& FriendData)
{
	if (!TargetListView)
	{
		return;
	}
	
	const FString Key = GetFriendKey(FriendData);
	
	if (TargetMap.Contains(Key))
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendsListWidget::AddFriendToList - Friend %s already in list"), 
			*FriendData.Nickname.ToString());
		return;
	}
	
	UFriendDataObject* DataObject = UFriendDataObject::CreateFromFriendData(this, FriendData);
	TargetMap.Add(Key, DataObject);
	TargetListView->AddItem(DataObject);
	
	if (UUserWidget* EntryWidget = GetEntryWidgetForItem(TargetListView, DataObject))
	{
		if (UFriendEntryWidget* FriendEntry = Cast<UFriendEntryWidget>(EntryWidget))
		{
			FriendEntry->PlayItemAddAnimation();
			
			// Set tooltip manager reference to avoid casting again from Entry itself
			if (TooltipManagerRef)
			{
				FriendEntry->SetTooltipManager(TooltipManagerRef);
			}
		}

		BP_OnItemAdded(TargetListView, EntryWidget);
	}
	
	UE_LOG(LogTemp, Verbose, TEXT("UFriendsListWidget::AddFriendToList - Added %s"), 
		*FriendData.Nickname.ToString());
}

void UFriendsListWidget::RemoveFriendFromList(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, const FFriendData& FriendData)
{
	if (!TargetListView)
	{
		return;
	}
	
	const FString Key = GetFriendKey(FriendData);
	const TObjectPtr<UFriendDataObject>* DataObjectPtr = TargetMap.Find(Key);
	
	if (!DataObjectPtr)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendsListWidget::RemoveFriendFromList - Friend %s not found"), 
			*FriendData.Nickname.ToString());
		return;
	}
	
	UFriendDataObject* DataObject = DataObjectPtr->Get();
	float AnimDuration = 0.0f;
	
	if (UUserWidget* EntryWidget = GetEntryWidgetForItem(TargetListView, DataObject))
	{
		if (UFriendEntryWidget* FriendEntry = Cast<UFriendEntryWidget>(EntryWidget))
		{
			AnimDuration = FriendEntry->PlayItemRemoveAnimation();
		}

		BP_OnItemRemoved(TargetListView, EntryWidget);
	}
	
	// Schedule removal after animation
	if (AnimDuration > 0.0f && GetWorld())
	{
		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle,
			[this, TargetListView, &TargetMap, DataObject, Key]()
			{
				RemoveFriendFromListInternal(TargetListView, TargetMap, DataObject, Key);
			},
			AnimDuration,
			false
		);
		
		PendingRemovalTimers.Add(Key, TimerHandle);
	}
	else
	{
		RemoveFriendFromListInternal(TargetListView, TargetMap, DataObject, Key);
	}
}

void UFriendsListWidget::RemoveFriendFromListInternal(UListView* TargetListView, TMap<FString, TObjectPtr<UFriendDataObject>>& TargetMap, UFriendDataObject* DataObject, const FString& Key)
{
	if (!TargetListView || !DataObject)
	{
		return;
	}
	
	TargetListView->RemoveItem(DataObject);
	TargetMap.Remove(Key);
	PendingRemovalTimers.Remove(Key);
	
	UE_LOG(LogTemp, Verbose, TEXT("UFriendsListWidget::RemoveFriendFromListInternal - Removed friend with key: %s"), *Key);
}

FString UFriendsListWidget::GetFriendKey(const FFriendData& FriendData)
{
	return FriendData.Nickname.ToString();
}

UUserWidget* UFriendsListWidget::GetEntryWidgetForItem(UListView* ListView, UObject* Item) const
{
	if (!ListView || !Item)
	{
		return nullptr;
	}
	
	return ListView->GetEntryWidgetFromItem(Item);
}