#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SURaceManager.generated.h"

class ASURaceCheckpoint;
class AActor;

UENUM(BlueprintType)
enum class ESURaceState : uint8
{
    Ready UMETA(DisplayName="Ready"),
    Running UMETA(DisplayName="Running"),
    Finished UMETA(DisplayName="Finished")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceProgressChanged, int32, PassedCheckpoints, int32, TotalCheckpoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceFinished, float, TotalSeconds, AActor*, Vehicle);

UCLASS()
class LOS_SANTOS_UNDERGROUND_API ASURaceManager : public AActor
{
    GENERATED_BODY()

public:
    ASURaceManager();

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Race")
    TArray<TObjectPtr<ASURaceCheckpoint>> Checkpoints;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    ESURaceState RaceState = ESURaceState::Ready;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 PassedCheckpoints = 0;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    float LastRaceSeconds = 0.0f;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceProgressChanged OnRaceProgressChanged;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceFinished OnRaceFinished;

    UFUNCTION(BlueprintCallable, Category="Race")
    void StartRace();

    UFUNCTION(BlueprintCallable, Category="Race")
    void ResetRace();

protected:
    virtual void BeginPlay() override;

private:
    float RaceStartTime = 0.0f;
    TWeakObjectPtr<AActor> RacingVehicle;

    UFUNCTION()
    void HandleCheckpointPassed(AActor* Vehicle, int32 CheckpointIndex);
};