// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameUIManagerSubsystem.generated.h"

class UFriendsService;
class UToastQueueManager;
class UTooltipManager;

/**
 * Subsistema que maneja todos los servicios de UI de manera centralizada
 */
UCLASS()
class GLOBANT_UIEXERCISE_API UGameUIManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Initialize the subsystem */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Deinitialize the subsystem */
	virtual void Deinitialize() override;

	/** Get the friends service */
	UFUNCTION(BlueprintCallable, Category = "UI Manager")
	UFriendsService* GetFriendsService() const { return FriendsService; }

	/** Get the global toast queue manager */
	UFUNCTION(BlueprintCallable, Category = "UI Manager")
	UToastQueueManager* GetToastQueueManager() const { return ToastQueueManager; }

	/** Get the global tooltip manager */
	UFUNCTION(BlueprintCallable, Category = "UI Manager")
	UTooltipManager* GetTooltipManager() const { return TooltipManager; }

private:
	/** Friends service instance */
	UPROPERTY()
	TObjectPtr<UFriendsService> FriendsService;

	/** Global toast queue manager - handles all toast notifications */
	UPROPERTY()
	TObjectPtr<UToastQueueManager> ToastQueueManager;

	/** Global tooltip manager - handles all tooltips across UI */
	UPROPERTY()
	TObjectPtr<UTooltipManager> TooltipManager;
};