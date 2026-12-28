#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "SUDrivePawn.generated.h"

/**
 * Base Chaos Vehicles pawn for the first playable car, SU-01 NIGHTRUN.
 * The vehicle mesh, wheel setup and physics assets must be assigned in an
 * Unreal Blueprint derived from this class.
 */
UCLASS()
class LOS_SANTOS_UNDERGROUND_API ASUDrivePawn : public AWheeledVehiclePawn
{
    GENERATED_BODY()

public:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void InputThrottle(float Value);
    void InputSteering(float Value);
    void InputBrake(float Value);
    void InputHandbrake(float Value);
};
