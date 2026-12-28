# LOS SANTOS: UNDERGROUND

Одиночная гоночная игра на Unreal Engine 5. Репозиторий содержит ранний C++ каркас, Blender-скрипт для blockout автомобиля SU-01 NIGHTRUN и техническую документацию. Это **не готовая игра и не проверенная сборка**.

## Цели проекта
- ПК: высокая детализация графики и физики.
- Android/iOS: отдельная оптимизированная конфигурация после стабилизации базовой версии.
- Первый автомобиль: SU-01 NIGHTRUN, задний привод.
- Основные системы: управление, физика, гонки, трафик, погода и открытый мир.

## Технологии
- Unreal Engine 5.4.
- C++ для базовых систем, Blueprints для настройки контента.
- Blender для подготовки моделей.

## Текущий статус
- Есть начальный C++ класс автомобиля с обработчиками газа, руля, тормоза и ручника; обработчики защищены проверкой Movement Component.
- Есть legacy Axis Mappings в `Config/DefaultInput.ini` для клавиатуры и стандартного геймпада.
- Подготовлена спецификация сенсорного управления для Android/iOS; экранный UMG-интерфейс ещё не реализован.
- Подготовлена спецификация HUD/телеметрии (скорость, обороты, передача); сам UMG-виджет ещё не создан.
- Есть Blender-скрипт, создающий геометрический blockout, armature-заготовку, rigid vertex groups и попытку экспорта FBX.
- Есть инструкции по Chaos Vehicles, FBX, тестовой карте и настройке Vehicle Blueprint.
- FBX ещё не проверен в Blender/Unreal; Physics Asset, Wheel Blueprints, Vehicle Blueprint и тестовая карта ещё не собраны.
- Добавлены C++ классы контрольной точки и менеджера гонки: обратный отсчёт, проверку уникальности точек и их порядка, фильтр Chaos wheeled vehicle, несколько кругов, прогресс и итоговое время; реализация ещё не компилировалась и не проверялась в UE 5.4.
- C++ проект ещё не компилировался в UE 5.4.

## Проверка исходников
- Статическая проверка: `python Tools/Validation/validate_project.py`.
- Инструкция: [статическая проверка проекта](Docs/STATIC_VALIDATION_RU.md).
- GitHub Actions запускает проверки при push и pull request в `main`.
- Проверка исходников не заменяет компиляцию C++ и тестирование в Unreal Engine 5.4.

## Документация
- [Статус проекта](Docs/PROJECT_STATUS_RU.md)
- [Дорожная карта](Docs/ROADMAP_RU.md)
- [Настройка ввода SU-01](Docs/SU01_INPUT_SETUP_RU.md)
- [Пайплайн модели SU-01](Docs/SU01_MODEL_PIPELINE_RU.md)
- [Настройка Chaos Vehicles](Docs/SU01_CHAOS_SETUP_RU.md)
- [Экспорт FBX и проверка в UE](Docs/SU01_FBX_EXPORT_CHECKLIST_RU.md)
- [Тестовая карта и первый запуск](Docs/SU01_TEST_TRACK_RU.md)
- [Настройка Vehicle Blueprint](Docs/SU01_BLUEPRINT_VEHICLE_SETUP_RU.md)
- [Схема мобильного управления](Docs/SU01_MOBILE_CONTROLS_RU.md)
- [HUD и телеметрия автомобиля](Docs/SU01_HUD_TELEMETRY_RU.md)
- [Система гонок и контрольные точки](Docs/SU01_RACE_SYSTEM_RU.md)

## Запуск
Для компиляции и запуска потребуется Unreal Engine 5.4 на поддерживаемом компьютере. Для выполнения Blender-скрипта потребуется Blender 3.6+ с включённым FBX Import/Export. Исходники сами по себе не являются устанавливаемой игрой.

## Ввод
`Config/DefaultInput.ini` содержит legacy Axis Mappings: W/S, A/D и Space. Они соответствуют `BindAxis` вызовам в `ASUDrivePawn`.