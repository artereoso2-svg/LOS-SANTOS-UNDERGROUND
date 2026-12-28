#!/usr/bin/env python3
"""Static project checks for LOS SANTOS: UNDERGROUND. No Unreal/Blender runtime required."""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
errors: list[str] = []
warnings: list[str] = []
passed: list[str] = []

def require(condition: bool, message: str) -> None:
    (passed if condition else errors).append(message)

def read(relative: str) -> str:
    path = ROOT / relative
    if not path.is_file():
        errors.append(f"Missing required file: {relative}")
        return ""
    return path.read_text(encoding="utf-8")

project_text = read('LOS_SANTOS_UNDERGROUND.uproject')
try:
    project = json.loads(project_text)
    require(project.get('EngineAssociation') == '5.4', 'uproject targets Unreal Engine 5.4')
    plugins = {item.get('Name'): item.get('Enabled') for item in project.get('Plugins', [])}
    require(plugins.get('ChaosVehiclesPlugin') is True, 'ChaosVehiclesPlugin is enabled')
except json.JSONDecodeError as exc:
    errors.append(f'uproject is invalid JSON: {exc}')

pawn_cpp = read('Source/LosSantosUnderground/Private/SUDrivePawn.cpp')
pawn_h = read('Source/LosSantosUnderground/Public/SUDrivePawn.h')
input_ini = read('Config/DefaultInput.ini')
bound_axes = set(re.findall(r'BindAxis\("([^"]+)"', pawn_cpp))
configured_axes = set(re.findall(r'AxisName="([^"]+)"', input_ini))
require(bool(bound_axes), 'vehicle pawn contains BindAxis mappings')
require(bound_axes <= configured_axes, 'all C++ axis bindings exist in DefaultInput.ini')
if bound_axes - configured_axes:
    errors.append('Unconfigured axes: ' + ', '.join(sorted(bound_axes - configured_axes)))
require('GetVehicleMovementComponent()' in pawn_cpp and 'SetThrottleInput' in pawn_cpp, 'vehicle throttle reaches Chaos movement component')
require('SetSteeringInput' in pawn_cpp and 'SetBrakeInput' in pawn_cpp and 'SetHandbrakeInput' in pawn_cpp, 'steering, brake and handbrake handlers exist')

race_h = read('Source/LosSantosUnderground/Public/SURaceManager.h')
race_cpp = read('Source/LosSantosUnderground/Private/SURaceManager.cpp')
checkpoint_h = read('Source/LosSantosUnderground/Public/SURaceCheckpoint.h')
checkpoint_cpp = read('Source/LosSantosUnderground/Private/SURaceCheckpoint.cpp')
for token, label in [('Countdown', 'race countdown state'), ('LapsToComplete', 'lap count setting'), ('OnRaceFinished', 'race finish event'), ('OnRaceLapChanged', 'lap progress event')]:
    require(token in race_h, f'{label} is declared')
for token, label in [('AdvanceCountdown', 'countdown callback'), ('SetTimer', 'countdown timer'), ('CheckpointIndex != Index', 'checkpoint order validation'), ('UniqueCheckpoints.Contains', 'duplicate checkpoint rejection'), ('Cast<AWheeledVehiclePawn>', 'Chaos wheeled vehicle type filter'), ('CheckpointIndex != PassedCheckpoints', 'sequential checkpoint gate'), ('CompletedLaps >=', 'lap completion condition'), ('OnRaceFinished.Broadcast', 'finish event broadcast')]:
    require(token in race_cpp, f'{label} is implemented')
require('OnComponentBeginOverlap.AddDynamic' in checkpoint_cpp, 'checkpoint overlap delegate is bound')
require('ECC_Pawn, ECR_Overlap' in checkpoint_cpp, 'checkpoint trigger overlaps Pawn channel')

blender_script = read('Tools/Blender/create_su01_blockout.py')
if blender_script:
    try:
        compile(blender_script, 'create_su01_blockout.py', 'exec')
        passed.append('Blender script passes Python syntax compilation (Blender API/runtime not tested)')
    except SyntaxError as exc:
        errors.append(f'Blender script syntax error: {exc}')

readme = read('README.md')
require('ещё не компилировался' in readme or 'ещё не компилировалась' in readme, 'README discloses that UE C++ has not been compiled')
warnings.extend([
    'This is static source validation only; it does not compile Unreal C++ or execute the game.',
    'Blender bpy operators, FBX export, vehicle physics, collision tuning and in-editor behavior still require runtime testing.',
    'Checkpoint trigger listens on the Pawn channel; the race manager rejects actors that are not AWheeledVehiclePawn.',
])

print('LOS SANTOS: UNDERGROUND — STATIC VALIDATION')
print(f'PASS: {len(passed)}')
for item in passed:
    print(f'  [OK] {item}')
print(f'FAIL: {len(errors)}')
for item in errors:
    print(f'  [FAIL] {item}')
print('WARNINGS:')
for item in warnings:
    print(f'  [!] {item}')
sys.exit(1 if errors else 0)