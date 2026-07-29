# XRControllerInput

<p align="center">
  <a href="README.md">
    <img src="https://img.shields.io/badge/🇬🇧-English-red?style=for-the-badge">
  </a>
  <a href="README.ru.md">
    <img src="https://img.shields.io/badge/🇷🇺-Русский-blue?style=for-the-badge">
  </a>
</p>

A small wrapper for reading VR controller input (Quest / Unity XR) directly from a native C++ Il2Cpp mod, using the [BNM](https://github.com/RedBrumbler/BNM-template) library.

Why this exists: if you're modding a Unity Il2Cpp game and need to check whether the trigger is pressed, read the stick position, or fire off haptics — you'd normally have to reach into `UnityEngine.XR.InputDevices` through reflection every single time. This class does that lookup once and caches it.

## Features

- Read button state (`TriggerButton`, `GripButton`, `PrimaryButton`, etc.)
- Read analog trigger/grip values
- Read joystick position (Vector2)
- Send haptic feedback to a controller

## Usage example

```cpp
#include "XRControllerInput.hpp"

using namespace XR;

// Check if the right trigger is pressed
bool pressed = ControllerInput::GetBool(BoolFeature::TriggerButton, Hand::Right);

// Get grip pressure on the left controller
float grip = ControllerInput::GetFloat(FloatFeature::Grip, Hand::Left);

// Read stick position
Vector2 stick = ControllerInput::GetVector2(Vector2Feature::Primary2DAxis, Hand::Right);

// Vibrate the right controller
ControllerInput::Vibrate(Hand::Right, 0.5f, 0.2f);
```

## Requirements

- A project with [BNM](https://github.com/RedBrumbler/BNM-template) set up
- A Unity Il2Cpp game with `UnityEngine.XR` support
- Android NDK (usually building for Quest)

## Installation

Drop `XRControllerInput.hpp` and `XRControllerInput.cpp` into your project and add them to your `CMakeLists.txt` / `Android.mk` like any other source file.

## Note

BNM exists in a few different forks with slightly different method signatures (`Class::GetMethod`, `GetExternMethod`, etc.). If something doesn't compile, double-check against the exact BNM version you have in your project.
