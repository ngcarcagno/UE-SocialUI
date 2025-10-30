// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/FriendsList/ViewModels/FriendsListViewModel.h"

#include "UI/FriendsList/Services/FriendsService.h"


UFriendsListViewModel::UFriendsListViewModel()
{
}

void UFriendsListViewModel::Initialize(UFriendsService* InFriendsService)
{
	FriendsService = InFriendsService;
	
	FriendsService->OnFriendConnectionChanged.AddDynamic(this, &UFriendsListViewModel::HandleFriendConnectionChanged);
	
	RefreshFriendsLists();
}

void UFriendsListViewModel::HandleFriendConnectionChanged(const FFriendData& FriendData, bool bConnected)
{
	if (bConnected)
	{
		DisconnectedFriends.Remove(FriendData);
		ConnectedFriends.Add(FriendData);

		OnFriendConnected.Broadcast(FriendData);
	}
	else
	{
		ConnectedFriends.Remove(FriendData);
		DisconnectedFriends.Add(FriendData);

		OnFriendDisconnected.Broadcast(FriendData);
	}
}

void UFriendsListViewModel::RefreshFriendsLists()
{
	TArray<FFriendData> AllFriends = FriendsService->GetAllFriends();
    
	ConnectedFriends.Empty();
	DisconnectedFriends.Empty();
    
	for (const FFriendData& Friend : AllFriends)
	{
		if (Friend.IsConnected())
		{
			ConnectedFriends.Add(Friend);
		}
		else
		{
			DisconnectedFriends.Add(Friend);
		}
	}
}

TArray<FFriendData> UFriendsListViewModel::GetConnectedFriends() const
{
	return ConnectedFriends;
}

TArray<FFriendData> UFriendsListViewModel::GetDisconnectedFriends() const
{
	return DisconnectedFriends;
}

int32 UFriendsListViewModel::GetConnectedFriendsCount() const
{
	return ConnectedFriends.Num();
}