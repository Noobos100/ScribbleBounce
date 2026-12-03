export module ControlBindings;

import std;
import Input;

export class ControlBindings
{
    std::array<KeyboardKey, 9> keys{
        KeyboardKey::Left,
        KeyboardKey::Right,
        KeyboardKey::Space,
        KeyboardKey::P,
        KeyboardKey::Up,
        KeyboardKey::Down,
        KeyboardKey::Enter,
        KeyboardKey::Escape,
        KeyboardKey::Backspace
    };

public:
    static constexpr std::array<ControlAction, 9> Actions{
        ControlAction::MoveLeft,
        ControlAction::MoveRight,
        ControlAction::UseAnvil,
        ControlAction::Pause,
        ControlAction::MenuUp,
        ControlAction::MenuDown,
        ControlAction::Confirm,
        ControlAction::Back,
        ControlAction::Backspace
    };

    [[nodiscard]] KeyboardKey Get(ControlAction action) const;
    [[nodiscard]] bool TrySet(ControlAction action, KeyboardKey key);
    [[nodiscard]] std::string_view GetActionName(ControlAction action) const;
    [[nodiscard]] std::string_view GetKeyName(KeyboardKey key) const;

    /// Loads any valid entries from controls.cfg, keeping defaults for missing or invalid ones.
    [[nodiscard]] std::expected<void, std::string> Load();
    /// Writes all current bindings to controls.cfg.
    [[nodiscard]] std::expected<void, std::string> Save() const;
};
