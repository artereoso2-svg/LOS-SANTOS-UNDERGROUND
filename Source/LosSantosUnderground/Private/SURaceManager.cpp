#include "SURaceManager.h"
#include "SURaceCheckpoint.h"

ASURaceManager::ASURaceManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ASURaceManager::BeginPlay()
{
    Super::BeginPlay();

    for (ASURaceCheckpoint* Checkpoint : Checkpoints)
    {
        if (Checkpoint)
        {
            Checkpoint->OnCheckpointPassed.AddDynamic(this, &ASURaceManager::HandleCheckpointPassed);
        }
    }

    ResetRace();
}

void ASURaceManager::StartRace()
{
    if (RaceState == ESURaceState::Running || Checkpoints.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Race: cannot start; race is already running or no checkpoints are assigned."));
        return;
    }

    PassedCheckpoints = 0;
    LastRaceSeconds = 0.0f;
    RacingVehicle.Reset();
    RaceStartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    RaceState = ESURaceState::Running;
    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());
}

void ASURaceManager::ResetRace()
{
    RaceState = ESURaceState::Ready;
    PassedCheckpoints = 0;
    LastRaceSeconds = 0.0f;
    RaceStartTime = 0.0f;
    RacingVehicle.Reset();
    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());
}

void ASURaceManager::HandleCheckpointPassed(AActor* Vehicle, int32 CheckpointIndex)
{
    if (RaceState != ESURaceState::Running || !Vehicle || !GetWorld())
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
    OnRaceProgressChanged.Broadcast(PassedCheckpoints, Checkpoints.Num());

    if (PassedCheckpoints >= Checkpoints.Num())
    {
        LastRaceSeconds = FMath::Max(0.0f, GetWorld()->GetTimeSeconds() - RaceStartTime);
        RaceState = ESURaceState::Finished;
        OnRaceFinished.Broadcast(LastRaceSeconds, Vehicle);
    }
}