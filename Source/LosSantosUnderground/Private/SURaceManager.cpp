#include "SURaceManager.h"
#include "SURaceCheckpoint.h"
#include "WheeledVehiclePawn.h"
#include "Engine/World.h"
#include "TimerManager.h"

ASURaceManager::ASURaceManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ASURaceManager::BeginPlay()
{
    Super::BeginPlay();

    for (int32 Index = 0; Index < Checkpoints.Num(); ++Index)
    {
        ASURaceCheckpoint* Checkpoint = Checkpoints[Index];
        if (Checkpoint)
        {
            Checkpoint->OnCheckpointPassed.AddDynamic(this, &ASURaceManager::HandleCheckpointPassed);
            if (Checkpoint->CheckpointIndex != Index)
            {
                UE_LOG(LogTemp, Error, TEXT("Race: checkpoint array position %d has index %d. They must match."), Index, Checkpoint->CheckpointIndex);
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Race: checkpoint at array position %d is missing."), Index);
        }
    }

    ResetRace();
}

void ASURaceManager::StartRace()
{
    if (RaceState == ESURaceState::Running || RaceState == ESURaceState::Countdown || Checkpoints.Num() == 0 || !GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("Race: cannot start; race is active, world is unavailable, or checkpoints are missing."));
        return;
    }

    TSet<const ASURaceCheckpoint*> UniqueCheckpoints;
    for (int32 Index = 0; Index < Checkpoints.Num(); ++Index)
    {
        const ASURaceCheckpoint* Checkpoint = Checkpoints[Index];
        if (!Checkpoint || Checkpoint->CheckpointIndex != Index || UniqueCheckpoints.Contains(Checkpoint))
        {
            UE_LOG(LogTemp, Error, TEXT("Race: checkpoint setup invalid or duplicated at position %d."), Index);
            return;
        }
        UniqueCheckpoints.Add(Checkpoint);
    }

    LapsToComplete = FMath::Clamp(LapsToComplete, 1, 20);
    CountdownSeconds = FMath::Clamp(CountdownSeconds, 0, 10);
    PassedCheckpoints = 0;
    CompletedLaps = 0;
    LastRaceSeconds = 0.0f;
    RacingVehicle.Reset();
    CountdownRemaining = FMath::Max(0, CountdownSeconds);

    if (CountdownRemaining > 0)
    {
        RaceState = ESURaceState::Countdown;
        OnRaceCountdownChanged.Broadcast(CountdownRemaining);
        GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ASURaceManager::AdvanceCountdown, 1.0f, true);
    }
    else
    {
        RaceState = ESURaceState::Running;
        RaceStartTime = GetWorld()->GetTimeSeconds();
    }

    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());
    OnRaceLapChanged.Broadcast(CompletedLaps, LapsToComplete);
}

void ASURaceManager::AdvanceCountdown()
{
    if (RaceState != ESURaceState::Countdown || !GetWorld())
    {
        if (GetWorld())
        {
            GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
        }
        return;
    }

    --CountdownRemaining;
    OnRaceCountdownChanged.Broadcast(CountdownRemaining);

    if (CountdownRemaining <= 0)
    {
        GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
        RaceStartTime = GetWorld()->GetTimeSeconds();
        RaceState = ESURaceState::Running;
    }
}

void ASURaceManager::ResetRace()
{
    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
    }
    RaceState = ESURaceState::Ready;
    PassedCheckpoints = 0;
    CompletedLaps = 0;
    CountdownRemaining = 0;
    LastRaceSeconds = 0.0f;
    RaceStartTime = 0.0f;
    RacingVehicle.Reset();
    OnRaceCountdownChanged.Broadcast(0);
    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());
    OnRaceLapChanged.Broadcast(CompletedLaps, LapsToComplete);
}

void ASURaceManager::HandleCheckpointPassed(AActor* Vehicle, int32 CheckpointIndex)
{
    if (RaceState != ESURaceState::Running || !Vehicle || !GetWorld() || !Cast<AWheeledVehiclePawn>(Vehicle))
    {
        return;
    }

    if (RacingVehicle.IsValid() && RacingVehicle.Get() != Vehicle)
    {
        return;
    }

    if (CheckpointIndex != PassedCheckpoints || !Checkpoints.IsValidIndex(CheckpointIndex))
    {
        return;
    }

    RacingVehicle = Vehicle;
    ++PassedCheckpoints;

    if (PassedCheckpoints >= Checkpoints.Num())
    {
        ++CompletedLaps;
        PassedCheckpoints = 0;
        OnRaceLapChanged.Broadcast(CompletedLaps, LapsToComplete);

        if (CompletedLaps >= LapsToComplete)
        {
            LastRaceSeconds = FMath::Max(0.0f, GetWorld()->GetTimeSeconds() - RaceStartTime);
            RaceState = ESURaceState::Finished;
            OnRaceProgressChanged.Broadcast(Checkpoints.Num(), Checkpoints.Num());
            OnRaceFinished.Broadcast(LastRaceSeconds, Vehicle);
            return;
        }
    }

    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());
}