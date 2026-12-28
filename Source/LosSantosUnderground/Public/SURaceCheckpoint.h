#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SURaceCheckpoint.generated.h"

class UBoxComponent;
class AActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSURaceCheckpointPassed, AActor*, Vehicle, int32, CheckpointIndex);

UCLASS()
class LOS_SANTOS_UNDERGROUND_API ASURaceCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    ASURaceCheckpoint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Race")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Race", meta=(ClampMin="0"))
    int32 CheckpointIndex = 0;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FSURaceCheckpointPassed OnCheckpointPassed;

protected:
    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};