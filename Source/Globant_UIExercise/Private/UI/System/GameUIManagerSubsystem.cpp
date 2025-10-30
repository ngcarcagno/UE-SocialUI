// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/System/GameUIManagerSubsystem.h"
#include "UI/FriendsList/Services/FriendsService.h"
#include "UI/ToastNotification/ToastQueueManager.h"
#include "UI/Tooltip/TooltipManager.h"

void UGameUIManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	FriendsService = NewObject<UFriendsService>(this);
	FriendsService->Initialize();
	
	ToastQueueManager = NewObject<UToastQueueManager>(this);
	TooltipManager = NewObject<UTooltipManager>(this);
}

void UGameUIManagerSubsystem::Deinitialize()
{
	// Cleanup managers
	if (TooltipManager)
	{
		TooltipManager->HideTooltip();
		TooltipManager = nullptr;
	}

	ToastQueueManager = nullptr;
	FriendsService = nullptr;

	Super::Deinitialize();
}