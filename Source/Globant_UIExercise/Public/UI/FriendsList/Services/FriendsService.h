// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/FriendsList/FriendsListTypes.h"
#include "UObject/Object.h"
#include "FriendsService.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFriendConnectionChanged, const FFriendData&, FriendData, bool, bIsConnected);

/**
 * Service layer for Friends functionality
 * Handles business logic and data access
 * Communicates with Model/Data layer
 */
UCLASS(BlueprintType)
class GLOBANT_UIEXERCISE_API UFriendsService : public UObject
{
	GENERATED_BODY()
	
public:

	UFriendsService();

	// Service initialization
	void Initialize();
	
	UFUNCTION(BlueprintCallable, Category = "Service")
	TArray<FFriendData> GetAllFriends() const;

	UFUNCTION(BlueprintCallable, Category = "Service")
	void SimulateRandomConnection();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnFriendConnectionChanged OnFriendConnectionChanged;

private:
	
	UPROPERTY()
	TObjectPtr<UDataTable> FriendsDataTable;

	UPROPERTY()
	TArray<FFriendData> CachedFriendsData;

	FTimerHandle RandomConnectionTimerHandle;

	void LoadFriendsFromDataTable();
	void OnRandomConnectionTick();
	FText GetRandomActivity() const;
};