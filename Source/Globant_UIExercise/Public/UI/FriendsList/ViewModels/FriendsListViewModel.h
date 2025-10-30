// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "UObject/Object.h"
#include "FriendsListViewModel.generated.h"

class UFriendsService;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFriendConnected, const FFriendData&, FriendData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFriendDisconnected, const FFriendData&, FriendData);

/**
 * ViewModel for Friends List UI
 * Acts as an intermediary between the View and the Service layer
 * Exposes data and events for UI consumption
 */
UCLASS(BlueprintType)
class GLOBANT_UIEXERCISE_API UFriendsListViewModel : public UObject
{
	GENERATED_BODY()

public:

	UFriendsListViewModel();
	
	UFUNCTION(BlueprintCallable, Category = "ViewModel")
	void Initialize(UFriendsService* InFriendsService);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "ViewModel")
	TArray<FFriendData> GetConnectedFriends() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "ViewModel")
	TArray<FFriendData> GetDisconnectedFriends() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "ViewModel")
	int32 GetConnectedFriendsCount() const;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnFriendConnected OnFriendConnected;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnFriendDisconnected OnFriendDisconnected;

private:
	
	UPROPERTY()
	TObjectPtr<UFriendsService> FriendsService;

	UPROPERTY()
	TArray<FFriendData> ConnectedFriends;

	UPROPERTY()
	TArray<FFriendData> DisconnectedFriends;

	// Service event handlers
	UFUNCTION()
	void HandleFriendConnectionChanged(const FFriendData& FriendData, bool bConnected);

	void RefreshFriendsLists();
};
