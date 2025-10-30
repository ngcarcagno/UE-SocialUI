// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/System/GameUIManagerSubsystem.h"
#include "UI/FriendsList/Services/FriendsService.h"
#include "UI/ToastNotification/ToastQueueManager.h"

void UGameUIManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	FriendsService = NewObject<UFriendsService>(this);
	FriendsService->Initialize();
	
	ToastQueueManager = NewObject<UToastQueueManager>(this);
}

void UGameUIManagerSubsystem::Deinitialize()
{
	ToastQueueManager = nullptr;
	FriendsService = nullptr;

	Super::Deinitialize();
}