#include "XRControllerInput.hpp"

#include <BNM/Loading.hpp>
#include <BNM/Method.hpp>
#include <BNM/ClassesManagement.hpp>
#include <BNM/BasicMonoStructures.hpp>
#include <Internals.hpp>

using namespace BNM;
using namespace BNM::Structures::Unity;
using namespace BNM::IL2CPP;

namespace XR {

std::string ControllerInput::ToString(BoolFeature f) {
    switch (f) {
        case BoolFeature::PrimaryButton:          return "PrimaryButton";
        case BoolFeature::PrimaryTouch:           return "PrimaryTouch";
        case BoolFeature::SecondaryButton:        return "SecondaryButton";
        case BoolFeature::SecondaryTouch:         return "SecondaryTouch";
        case BoolFeature::GripButton:             return "GripButton";
        case BoolFeature::TriggerButton:          return "TriggerButton";
        case BoolFeature::MenuButton:             return "MenuButton";
        case BoolFeature::Primary2DAxisClick:     return "Primary2DAxisClick";
        case BoolFeature::Primary2DAxisTouch:     return "Primary2DAxisTouch";
        case BoolFeature::Secondary2DAxisClick:   return "Secondary2DAxisClick";
        case BoolFeature::Secondary2DAxisTouch:   return "Secondary2DAxisTouch";
    }
    return "Unknown";
}

std::string ControllerInput::ToString(FloatFeature f) {
    switch (f) {
        case FloatFeature::Trigger: return "Trigger";
        case FloatFeature::Grip:    return "Grip";
    }
    return "Unknown";
}

std::string ControllerInput::ToString(Vector2Feature f) {
    switch (f) {
        case Vector2Feature::Primary2DAxis:   return "Primary2DAxis";
        case Vector2Feature::Secondary2DAxis: return "Secondary2DAxis";
    }
    return "Unknown";
}

void ControllerInput::EnsureInitialized() {
    if (initialized) return;

    inputDevicesClass = Class("UnityEngine.XR", "InputDevices");

    auto getDeviceAtNode = inputDevicesClass.GetMethod<DeviceHandle>("GetDeviceAtXRNode", 1);
    leftDevice  = getDeviceAtNode(static_cast<int>(Hand::Left));
    rightDevice = getDeviceAtNode(static_cast<int>(Hand::Right));

    initialized = true;
}

DeviceHandle& ControllerInput::GetDevice(Hand hand) {
    EnsureInitialized();
    return hand == Hand::Left ? leftDevice : rightDevice;
}

bool ControllerInput::GetBool(BoolFeature feature, Hand hand) {
    auto& device = GetDevice(hand);

    bool value = false;
    static auto method = inputDevicesClass.GetMethod<bool>("TryGetFeatureValue_bool", 3);
    if (method.IsValid()) {
        if (!method(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return false;
    } else {
        auto tryGet = (bool(*)(BNM::Types::ulong, Mono::String*, bool*))
            BNM::GetExternMethod("UnityEngine.XR.InputDevices::TryGetFeatureValue_bool");
        if (!tryGet || !tryGet(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return false;
    }
    return value;
}

float ControllerInput::GetFloat(FloatFeature feature, Hand hand) {
    auto& device = GetDevice(hand);

    float value = 0.f;
    static auto method = inputDevicesClass.GetMethod<bool>("TryGetFeatureValue_float", 3);
    if (method.IsValid()) {
        if (!method(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return 0.f;
    } else {
        auto tryGet = (bool(*)(BNM::Types::ulong, Mono::String*, float*))
            BNM::GetExternMethod("UnityEngine.XR.InputDevices::TryGetFeatureValue_float");
        if (!tryGet || !tryGet(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return 0.f;
    }
    return value;
}

Vector2 ControllerInput::GetVector2(Vector2Feature feature, Hand hand) {
    auto& device = GetDevice(hand);

    Vector2 value = Vector2::zero;
    static auto method = inputDevicesClass.GetMethod<bool>("TryGetFeatureValue_Vector2f", 3);
    if (method.IsValid()) {
        if (!method(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return Vector2::zero;
    } else {
        auto tryGet = (bool(*)(BNM::Types::ulong, Mono::String*, Vector2*))
            BNM::GetExternMethod("UnityEngine.XR.InputDevices::TryGetFeatureValue_Vector2f");
        if (!tryGet || !tryGet(device.m_DeviceId, CreateMonoString(ToString(feature)), &value))
            return Vector2::zero;
    }
    return value;
}

void ControllerInput::Vibrate(Hand hand, float amplitude, float duration) {
    auto& device = GetDevice(hand);

    static auto method = inputDevicesClass.GetMethod<void>("SendHapticImpulse", 4);
    if (method.IsValid()) {
        method(device.m_DeviceId, 0u, amplitude, duration);
        return;
    }

    auto sendHaptic = (void(*)(BNM::Types::ulong, uint32_t, float, float))
        BNM::GetExternMethod("UnityEngine.XR.InputDevices::SendHapticImpulse");
    if (sendHaptic)
        sendHaptic(device.m_DeviceId, 0u, amplitude, duration);
}

}
