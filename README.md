# LOS SANTOS: UNDERGROUND

Одиночная гоночная игра на Unreal Engine 5. Репозиторий содержит ранний C++ каркас, Blender-скрипт для blockout автомобиля SU-01 NIGHTRUN и техническую документацию. Это **не готовая игра и не проверенная сборка**.

## Цели проекта

- ПК: высокая детализация графики и физики.
- Android/iOS: отдельная оптимизированная конфигурация после стабилизации базовой версии.
- Первый автомобиль: SU-01 NIGHTRUN, задний привод.
- Основные системы: управление, физика, гонки, трафик, погода и открытый мир.

## Технологии

- Unreal Engine 5.4 (текущая конфигурация проекта).
- C++ для базовых систем, Blueprints для настройки контента.
- Blender для подготовки моделей.

## Текущий статус

- Есть начальный C++ класс автомобиля и базовые Axis Bindings.
- Есть Blender-скрипт, создающий геометрический blockout, armature-заготовку, rigid vertex groups и попытку экспорта FBX.
- Есть инструкции по Chaos Vehicles, FBX и тестовой карте.
- FBX ещё не проверен в Blender/Unreal; Wheel Blueprints, Physics Asset, Vehicle Blueprint и тестовая карта ещё не собраны.
- C++ проект ещё не компилировался в UE 5.4.

## Документация

- [Статус проекта](Docs/PROJECT_STATUS_RU.md)
- [Дорожная карта](Docs/ROADMAP_RU.md)
- [Настройка ввода SU-01](Docs/SU01_INPUT_SETUP_RU.md)
- [Пайплайн модели SU-01](Docs/SU01_MODEL_PIPELINE_RU.md)
- [Настройка Chaos Vehicles](Docs/SU01_CHAOS_SETUP_RU.md)
- [Экспорт FBX и проверка в UE](Docs/SU01_FBX_EXPORT_CHECKLIST_RU.md)
- [Тестовая карта и первый запуск](Docs/SU01_TEST_TRACK_RU.md)

## Запуск

Для компиляции и запуска потребуется Unreal Engine 5.4 на поддерживаемом компьютере. Для выполнения Blender-скрипта потребуется Blender 3.6+ с включённым FBX Import/Export. Исходники сами по себе не являются устанавливаемой игрой.

## Ввод

В `Config/DefaultInput.ini` добавлены legacy Axis Mappings для клавиатуры: W/S, A/D и Space. Они соответствуют текущим `BindAxis` вызовам в `ASUDrivePawn`.
