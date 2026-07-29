#pragma once

#include <BNM/Class.hpp>
#include <BNM/UnityStructures/Vector2.hpp>
#include <string>

using namespace BNM;
using namespace BNM::Structures::Unity;

namespace XR {

    // То, что нам возвращает Unity из GetDeviceAtXRNode (InputDevice struct)
    struct DeviceHandle {
        BNM::Types::ulong m_DeviceId;
        BNM::Types::ulong deviceId;
    };

    // Значения соответствуют UnityEngine.XR.XRNode (LeftHand = 4, RightHand = 5)
    enum class Hand : int {
        Left  = 4,
        Right = 5
    };

    enum class BoolFeature {
        PrimaryButton,
        PrimaryTouch,
        SecondaryButton,
        SecondaryTouch,
        GripButton,
        TriggerButton,
        MenuButton,
        Primary2DAxisClick,
        Primary2DAxisTouch,
        Secondary2DAxisClick,
        Secondary2DAxisTouch
    };

    enum class FloatFeature {
        Trigger,
        Grip
    };

    enum class Vector2Feature {
        Primary2DAxis,
        Secondary2DAxis
    };

    class ControllerInput {
    public:
        static bool GetBool(BoolFeature feature, Hand hand);
        static float GetFloat(FloatFeature feature, Hand hand);
        static Vector2 GetVector2(Vector2Feature feature, Hand hand);
        static void Vibrate(Hand hand, float amplitude, float duration);

    private:
        static void EnsureInitialized();
        static DeviceHandle& GetDevice(Hand hand);

        static std::string ToString(BoolFeature f);
        static std::string ToString(FloatFeature f);
        static std::string ToString(Vector2Feature f);

        static inline bool initialized = false;
        static inline Class inputDevicesClass;
        static inline DeviceHandle leftDevice{};
        static inline DeviceHandle rightDevice{};
    };

}
