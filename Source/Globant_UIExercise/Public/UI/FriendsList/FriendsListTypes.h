#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "FriendsListTypes.generated.h"

/**
 * Friend connection status
 */
UENUM(BlueprintType)
enum class EFriendStatus : uint8
{
	Online,
	Offline,
	Away,
	Busy
};

/**
 * Core friend data structure
 */
USTRUCT(BlueprintType)
struct FFriendData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
    FText Nickname;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
    int32 Level;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
    EFriendStatus Status;

    /** Current activity (e.g., "Playing Battle Royale", "In Lobby", etc.) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
    FText Activity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
    FDateTime LastConnectionTime;

    // Constructor
    FFriendData()
        : Nickname(FText::GetEmpty())
        , Level(1)
        , Status(EFriendStatus::Offline)
        , Activity(FText::GetEmpty())
        , LastConnectionTime(FDateTime::Now())
    {}

    /** Check if friend is connected (any status except Offline) */
    bool IsConnected() const
    {
        return Status != EFriendStatus::Offline;
    }

    /** Get status display text */
    FText GetStatusText() const
    {
        switch (Status)
        {
            case EFriendStatus::Online:
                return FText::FromString(TEXT("Online"));
            case EFriendStatus::Away:
                return FText::FromString(TEXT("Away"));
            case EFriendStatus::Busy:
                return FText::FromString(TEXT("Busy"));
            case EFriendStatus::Offline:
            default:
                return FText::FromString(TEXT("Offline"));
        }
    }

    /** Get activity or fallback to status if offline */
    FText GetDisplayActivity() const
    {
        if (Status == EFriendStatus::Offline)
        {
            return FText::GetEmpty(); // Or return "Offline"
        }
        
        return Activity.IsEmpty() ? FText::FromString(TEXT("Online")) : Activity;
    }

    // Equality operator - Required for TArray::Remove()
    bool operator==(const FFriendData& Other) const
    {
        return Nickname.EqualTo(Other.Nickname);
    }

    // Inequality operator
    bool operator!=(const FFriendData& Other) const
    {
        return !(*this == Other);
    }

    // GetTypeHash for using FFriendData in TMap or TSet
    friend uint32 GetTypeHash(const FFriendData& FriendData)
    {
        return GetTypeHash(FriendData.Nickname.ToString());
    }
};

/**
 * DataTable wrapper for FFriendData
 */
USTRUCT(BlueprintType)
struct FFriendDataTableRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend Data")
	FFriendData FriendData;

	FFriendDataTableRow()
		: FriendData()
	{}
};

/**
 * UObject wrapper for FFriendData to use with ListView
 */
UCLASS(BlueprintType)
class GLOBANT_UIEXERCISE_API UFriendDataObject : public UObject
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadWrite, Category = "Friend Data")
    FFriendData FriendData;

    static UFriendDataObject* CreateFromFriendData(UObject* Outer, const FFriendData& InFriendData)
    {
        UFriendDataObject* DataObject = NewObject<UFriendDataObject>(Outer);
        DataObject->FriendData = InFriendData;
        return DataObject;
    }
};