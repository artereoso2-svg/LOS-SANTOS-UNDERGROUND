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
    Countdown UMETA(DisplayName="Countdown"),
    Running UMETA(DisplayName="Running"),
    Finished UMETA(DisplayName="Finished")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceProgressChanged, int32, PassedCheckpoints, int32, TotalCheckpoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceFinished, float, TotalSeconds, AActor*, Vehicle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSURaceCountdownChanged, int32, SecondsRemaining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceLapChanged, int32, CompletedLaps, int32, TotalLaps);

UCLASS()
class LOS_SANTOS_UNDERGROUND_API ASURaceManager : public AActor
{
    GENERATED_BODY()

public:
    ASURaceManager();

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Race")
    TArray<TObjectPtr<ASURaceCheckpoint>> Checkpoints;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Race", meta=(ClampMin="1", ClampMax="20"))
    int32 LapsToComplete = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Race", meta=(ClampMin="0", ClampMax="10"))
    int32 CountdownSeconds = 3;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    ESURaceState RaceState = ESURaceState::Ready;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 PassedCheckpoints = 0;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 CompletedLaps = 0;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 CountdownRemaining = 0;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    float LastRaceSeconds = 0.0f;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceProgressChanged OnRaceProgressChanged;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceFinished OnRaceFinished;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceCountdownChanged OnRaceCountdownChanged;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceLapChanged OnRaceLapChanged;

    UFUNCTION(BlueprintCallable, Category="Race")
    void StartRace();

    UFUNCTION(BlueprintCallable, Category="Race")
    void ResetRace();

protected:
    virtual void BeginPlay() override;

private:
    float RaceStartTime = 0.0f;
    FTimerHandle CountdownTimerHandle;
    TWeakObjectPtr<AActor> RacingVehicle;

    UFUNCTION()
    void HandleCheckpointPassed(AActor* Vehicle, int32 CheckpointIndex);

    void AdvanceCountdown();
};