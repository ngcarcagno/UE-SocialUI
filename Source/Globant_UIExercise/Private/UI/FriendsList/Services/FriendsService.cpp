// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/FriendsList/Services/FriendsService.h"


UFriendsService::UFriendsService()
{
}

void UFriendsService::Initialize()
{
	// TODO: Mejorar esta carga para ser más segura y no hardcodear el path
	UDataTable* DataTable = LoadObject<UDataTable>(
		nullptr, 
		TEXT("/Game/UI/FriendsList/Data/DT_FriendsData.DT_FriendsData")
	);
	
	if (DataTable)
	{
		FriendsDataTable = DataTable;
		LoadFriendsFromDataTable();
    
		// Iniciar simulación de conexiones aleatorias
		GetWorld()->GetTimerManager().SetTimer(
			RandomConnectionTimerHandle,
			this,
			&UFriendsService::OnRandomConnectionTick,
			FMath::RandRange(3.0f, 8.0f),
			true
		);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UFriendsService::Initialize - Failed to load Friends DataTable"));
	}
}

void UFriendsService::LoadFriendsFromDataTable()
{
	if (!FriendsDataTable) return;
    
	TArray<FFriendDataTableRow*> Rows;
	FriendsDataTable->GetAllRows<FFriendDataTableRow>("", Rows);
	CachedFriendsData.Empty();
	
	for (const FFriendDataTableRow* Row : Rows)
	{
		CachedFriendsData.Add(Row->FriendData);
	}
}


TArray<FFriendData> UFriendsService::GetAllFriends() const
{
	return CachedFriendsData;
}

void UFriendsService::SimulateRandomConnection()
{
	OnRandomConnectionTick();
}


void UFriendsService::OnRandomConnectionTick()
{
	if (CachedFriendsData.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("UFriendsService::OnRandomConnectionTick - No friends in cache"));
        return;
    }

    // Seleccionar amigo aleatorio
    const int32 RandomIndex = FMath::RandRange(0, CachedFriendsData.Num() - 1);
    FFriendData& Friend = CachedFriendsData[RandomIndex];
	
	if (Friend.IsConnected())
    {
        Friend.Status = EFriendStatus::Offline;
        Friend.Activity = FText::GetEmpty();
        
        UE_LOG(LogTemp, Log, TEXT("UFriendsService::OnRandomConnectionTick - Friend DISCONNECTED: %s"), 
            *Friend.Nickname.ToString());
    }
    else
    {
        const int32 RandomStatus = FMath::RandRange(0, 2);
        switch (RandomStatus)
        {
            case 0:
                Friend.Status = EFriendStatus::Online;
                break;
            case 1:
                Friend.Status = EFriendStatus::Away;
                break;
            case 2:
                Friend.Status = EFriendStatus::Busy;
                break;
            default:
                Friend.Status = EFriendStatus::Online;
                break;
        }
        
        // Asignar actividad aleatoria
        Friend.Activity = GetRandomActivity();
        
        UE_LOG(LogTemp, Log, TEXT("UFriendsService::OnRandomConnectionTick - Friend CONNECTED: %s | Status: %s | Activity: %s"), 
            *Friend.Nickname.ToString(),
            *Friend.GetStatusText().ToString(),
            *Friend.Activity.ToString());
    }
    
    // Actualizar timestamp
    Friend.LastConnectionTime = FDateTime::Now();
	
    const bool bIsNowConnected = Friend.IsConnected();
    OnFriendConnectionChanged.Broadcast(Friend, bIsNowConnected);
}

FText UFriendsService::GetRandomActivity() const
{
	// Pool de actividades posibles (estilo Fortnite)
	static const TArray<FString> Activities = {
		TEXT("Playing Battle Royale"),
		TEXT("Playing Zero Build"),
		TEXT("Playing Ranked Mode"),
		TEXT("Playing Build Mode"),
		TEXT("Playing Creative Mode"),
		TEXT("Playing Team Rumble"),
		TEXT("Playing Save the World"),
		TEXT("Playing Duos"),
		TEXT("Playing Squads"),
		TEXT("Playing Solo"),
		TEXT("In Lobby"),
		TEXT("In Match - Squads"),
		TEXT("In Match - Duos"),
		TEXT("In Match - Solo"),
		TEXT("Browsing Item Shop"),
		TEXT("Customizing Locker"),
		TEXT("Watching Replays"),
		TEXT("In Creative Hub"),
		TEXT("Editing Island"),
		TEXT("Completing Challenges")
	};
    
	const int32 RandomIndex = FMath::RandRange(0, Activities.Num() - 1);
	return FText::FromString(Activities[RandomIndex]);
}
