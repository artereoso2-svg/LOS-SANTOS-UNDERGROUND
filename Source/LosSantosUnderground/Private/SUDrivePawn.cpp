#include "SUDrivePawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/InputComponent.h"

void ASUDrivePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (!PlayerInputComponent)
    {
        return;
    }

    // Create these Axis Mappings in Project Settings > Input.
    PlayerInputComponent->BindAxis("VehicleThrottle", this, &ASUDrivePawn::InputThrottle);
    PlayerInputComponent->BindAxis("VehicleSteering", this, &ASUDrivePawn::InputSteering);
    PlayerInputComponent->BindAxis("VehicleBrake", this, &ASUDrivePawn::InputBrake);
    PlayerInputComponent->BindAxis("VehicleHandbrake", this, &ASUDrivePawn::InputHandbrake);
}

void ASUDrivePawn::InputThrottle(float Value)
{
    GetVehicleMovementComponent()->SetThrottleInput(FMath::Clamp(Value, 0.0f, 1.0f));
}

void ASUDrivePawn::InputSteering(float Value)
{
    GetVehicleMovementComponent()->SetSteeringInput(FMath::Clamp(Value, -1.0f, 1.0f));
}

void ASUDrivePawn::InputBrake(float Value)
{
    GetVehicleMovementComponent()->SetBrakeInput(FMath::Clamp(Value, 0.0f, 1.0f));
}

void ASUDrivePawn::InputHandbrake(float Value)
{
    GetVehicleMovementComponent()->SetHandbrakeInput(Value > 0.1f);
}
