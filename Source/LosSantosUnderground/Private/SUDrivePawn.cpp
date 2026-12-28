#include "SUDrivePawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/InputComponent.h"

void ASUDrivePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (!PlayerInputComponent)
    {
        UE_LOG(LogTemp, Warning, TEXT("SU-01: PlayerInputComponent is missing; vehicle input was not bound."));
        return;
    }

    // These names must match Config/DefaultInput.ini (Project Settings > Input).
    PlayerInputComponent->BindAxis("VehicleThrottle", this, &ASUDrivePawn::InputThrottle);
    PlayerInputComponent->BindAxis("VehicleSteering", this, &ASUDrivePawn::InputSteering);
    PlayerInputComponent->BindAxis("VehicleBrake", this, &ASUDrivePawn::InputBrake);
    PlayerInputComponent->BindAxis("VehicleHandbrake", this, &ASUDrivePawn::InputHandbrake);
}

void ASUDrivePawn::InputThrottle(float Value)
{
    if (auto* Movement = GetVehicleMovementComponent())
    {
        Movement->SetThrottleInput(FMath::Clamp(Value, 0.0f, 1.0f));
    }
}

void ASUDrivePawn::InputSteering(float Value)
{
    if (auto* Movement = GetVehicleMovementComponent())
    {
        Movement->SetSteeringInput(FMath::Clamp(Value, -1.0f, 1.0f));
    }
}

void ASUDrivePawn::InputBrake(float Value)
{
    if (auto* Movement = GetVehicleMovementComponent())
    {
        Movement->SetBrakeInput(FMath::Clamp(Value, 0.0f, 1.0f));
    }
}

void ASUDrivePawn::InputHandbrake(float Value)
{
    if (auto* Movement = GetVehicleMovementComponent())
    {
        Movement->SetHandbrakeInput(Value > 0.1f);
    }
}
