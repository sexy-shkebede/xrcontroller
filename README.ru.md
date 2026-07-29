# XRControllerInput

<p align="center">
  <a href="README.md">
    <img src="https://img.shields.io/badge/🇬🇧-English-red?style=for-the-badge">
  </a>
  <a href="README.ru.md">
    <img src="https://img.shields.io/badge/🇷🇺-Русский-blue?style=for-the-badge">
  </a>
</p>

Маленькая обёртка для чтения ввода с VR-контроллеров (Quest / Unity XR) прямо из нативного C++ мода на Il2Cpp, через библиотеку [BNM](https://github.com/RedBrumbler/BNM-template).

Зачем это нужно: если ты пишешь мод для Unity-игры на Il2Cpp и хочешь узнать, нажат ли триггер, куда наклонён стик или потрясти контроллер — обычно приходится каждый раз вручную лезть в `UnityEngine.XR.InputDevices` через рефлексию. Этот класс делает это за тебя один раз и кэширует результат.

## Что умеет

- Читать кнопки (`TriggerButton`, `GripButton`, `PrimaryButton` и т.д.)
- Читать аналоговые значения триггера и грипа
- Читать положение стика (Vector2)
- Отправлять вибрацию на контроллер

## Пример использования

```cpp
#include "XRControllerInput.hpp"

using namespace XR;

// Проверить, зажат ли триггер на правом контроллере
bool pressed = ControllerInput::GetBool(BoolFeature::TriggerButton, Hand::Right);

// Получить силу нажатия грипа на левом
float grip = ControllerInput::GetFloat(FloatFeature::Grip, Hand::Left);

// Куда наклонён стик
Vector2 stick = ControllerInput::GetVector2(Vector2Feature::Primary2DAxis, Hand::Right);

// Тряхнуть правый контроллер
ControllerInput::Vibrate(Hand::Right, 0.5f, 0.2f);
```

## Требования

- Проект с подключённой библиотекой [BNM](https://github.com/RedBrumbler/BNM-template)
- Il2Cpp-игра на Unity с поддержкой `UnityEngine.XR`
- Android NDK (сборка обычно идёт под Quest)

## Установка

Просто скопируй `XRControllerInput.hpp` и `XRControllerInput.cpp` к себе в проект и подключи в `CMakeLists.txt` / `Android.mk`, как остальные исходники.

## Важно

Библиотека BNM существует в нескольких форках с чуть разными сигнатурами методов (`Class::GetMethod`, `GetExternMethod` и т.д.). Если что-то не собирается — сверься с той версией BNM, которая подключена у тебя в проекте.
