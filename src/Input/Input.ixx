export module Input;

import std;

/// Device-independent controls consumed by gameplay.
export struct InputState
{
    /// Horizontal axis, normalized to the inclusive range [-1, 1].
    float horizontalMovement{};
    /// True while the anvil action is held.
    bool anvilHeld{};
    /// One-frame action flags, cleared by the provider after being read.
    bool pausePressed{};
    bool menuUpPressed{};
    bool menuDownPressed{};
    bool menuConfirmPressed{};
    bool menuBackPressed{};
    bool backspacePressed{};
    std::u32string textInput;
};

/// Interface for translating any input device into gameplay controls.
export class InputProvider
{
public:
    virtual ~InputProvider() = default;
    /// Returns the current held controls and consumes one-frame actions.
    virtual InputState GetState() = 0;
};
