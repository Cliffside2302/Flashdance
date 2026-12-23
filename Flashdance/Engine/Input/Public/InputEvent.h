#pragma once




enum class InputEventType
{
    KeyDown,
    KeyUp,
    MouseMove,
    MouseButtonDown,
    MouseButtonUp
};

enum MouseButton : unsigned char
{
    MOUSE_LEFT,
    MOUSE_RIGHT,
    MOUSE_MIDDLE,
    MOUSE_4,
    MOUSE_5,

    NUM_MOUSE_BUTTONS,
};

//For Input ADAPTER - only input translation, no FORWARD, etc
struct InputEvent
{
    InputEventType type{};

    // Keyboard
    unsigned int keyCode = 0;

    // Mouse movement
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;

    // Mouse buttons
    MouseButton mouseButton = MouseButton::MOUSE_LEFT;
};
