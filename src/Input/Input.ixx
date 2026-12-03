export module Input;

import std;

export enum class ControlAction
{
    MoveLeft,
    MoveRight,
    UseAnvil,
    Pause,
    MenuUp,
    MenuDown,
    Confirm,
    Back,
    Backspace
};

/// Keyboard keys accepted by the controls screen and persisted in the config file.
export enum class KeyboardKey
{
    A = 'A',
    B = 'B',
    C = 'C',
    D = 'D',
    E = 'E',
    F = 'F',
    G = 'G',
    H = 'H',
    I = 'I',
    J = 'J',
    K = 'K',
    L = 'L',
    M = 'M',
    N = 'N',
    O = 'O',
    P = 'P',
    Q = 'Q',
    R = 'R',
    S = 'S',
    T = 'T',
    U = 'U',
    V = 'V',
    W = 'W',
    X = 'X',
    Y = 'Y',
    Z = 'Z',
    Num0 = '0',
    Num1 = '1',
    Num2 = '2',
    Num3 = '3',
    Num4 = '4',
    Num5 = '5',
    Num6 = '6',
    Num7 = '7',
    Num8 = '8',
    Num9 = '9',
    Space = 256,
    Enter,
    Escape,
    Backspace,
    Tab,
    Left,
    Right,
    Up,
    Down
};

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
    std::optional<KeyboardKey> keyPressed;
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
