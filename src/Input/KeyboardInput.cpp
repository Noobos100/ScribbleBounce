module;
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

module KeyboardInput;

namespace
{
constexpr std::array keyMappings{
    std::pair{KeyboardKey::A, sf::Keyboard::Key::A},
    std::pair{KeyboardKey::B, sf::Keyboard::Key::B},
    std::pair{KeyboardKey::C, sf::Keyboard::Key::C},
    std::pair{KeyboardKey::D, sf::Keyboard::Key::D},
    std::pair{KeyboardKey::E, sf::Keyboard::Key::E},
    std::pair{KeyboardKey::F, sf::Keyboard::Key::F},
    std::pair{KeyboardKey::G, sf::Keyboard::Key::G},
    std::pair{KeyboardKey::H, sf::Keyboard::Key::H},
    std::pair{KeyboardKey::I, sf::Keyboard::Key::I},
    std::pair{KeyboardKey::J, sf::Keyboard::Key::J},
    std::pair{KeyboardKey::K, sf::Keyboard::Key::K},
    std::pair{KeyboardKey::L, sf::Keyboard::Key::L},
    std::pair{KeyboardKey::M, sf::Keyboard::Key::M},
    std::pair{KeyboardKey::N, sf::Keyboard::Key::N},
    std::pair{KeyboardKey::O, sf::Keyboard::Key::O},
    std::pair{KeyboardKey::P, sf::Keyboard::Key::P},
    std::pair{KeyboardKey::Q, sf::Keyboard::Key::Q},
    std::pair{KeyboardKey::R, sf::Keyboard::Key::R},
    std::pair{KeyboardKey::S, sf::Keyboard::Key::S},
    std::pair{KeyboardKey::T, sf::Keyboard::Key::T},
    std::pair{KeyboardKey::U, sf::Keyboard::Key::U},
    std::pair{KeyboardKey::V, sf::Keyboard::Key::V},
    std::pair{KeyboardKey::W, sf::Keyboard::Key::W},
    std::pair{KeyboardKey::X, sf::Keyboard::Key::X},
    std::pair{KeyboardKey::Y, sf::Keyboard::Key::Y},
    std::pair{KeyboardKey::Z, sf::Keyboard::Key::Z},
    std::pair{KeyboardKey::Num0, sf::Keyboard::Key::Num0},
    std::pair{KeyboardKey::Num1, sf::Keyboard::Key::Num1},
    std::pair{KeyboardKey::Num2, sf::Keyboard::Key::Num2},
    std::pair{KeyboardKey::Num3, sf::Keyboard::Key::Num3},
    std::pair{KeyboardKey::Num4, sf::Keyboard::Key::Num4},
    std::pair{KeyboardKey::Num5, sf::Keyboard::Key::Num5},
    std::pair{KeyboardKey::Num6, sf::Keyboard::Key::Num6},
    std::pair{KeyboardKey::Num7, sf::Keyboard::Key::Num7},
    std::pair{KeyboardKey::Num8, sf::Keyboard::Key::Num8},
    std::pair{KeyboardKey::Num9, sf::Keyboard::Key::Num9},
    std::pair{KeyboardKey::Space, sf::Keyboard::Key::Space},
    std::pair{KeyboardKey::Enter, sf::Keyboard::Key::Enter},
    std::pair{KeyboardKey::Escape, sf::Keyboard::Key::Escape},
    std::pair{KeyboardKey::Backspace, sf::Keyboard::Key::Backspace},
    std::pair{KeyboardKey::Tab, sf::Keyboard::Key::Tab},
    std::pair{KeyboardKey::Left, sf::Keyboard::Key::Left},
    std::pair{KeyboardKey::Right, sf::Keyboard::Key::Right},
    std::pair{KeyboardKey::Up, sf::Keyboard::Key::Up},
    std::pair{KeyboardKey::Down, sf::Keyboard::Key::Down}
};

sf::Keyboard::Key ToSfmlKey(const KeyboardKey key)
{
    for (const auto& [inputKey, sfmlKey] : keyMappings)
    {
        if (inputKey == key)
            return sfmlKey;
    }
    return sf::Keyboard::Key::Unknown;
}

std::optional<KeyboardKey> ToKeyboardKey(const sf::Keyboard::Key key)
{
    for (const auto& [inputKey, sfmlKey] : keyMappings)
    {
        if (sfmlKey == key)
            return inputKey;
    }
    return std::nullopt;
}
}

KeyboardInput::KeyboardInput(ControlBindings& bindings)
    : bindings(bindings)
{
}

void KeyboardInput::ProcessEvent(const sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (!this->keyPressed)
            this->keyPressed = ToKeyboardKey(keyPressed->code);

        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::Pause)))
            pausePressed = true;
        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::MenuUp)))
            menuUpPressed = true;
        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::MenuDown)))
            menuDownPressed = true;
        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::Confirm)))
            menuConfirmPressed = true;
        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::Back)))
            menuBackPressed = true;
        if (keyPressed->code == ToSfmlKey(bindings.Get(ControlAction::Backspace)))
            backspacePressed = true;
    }

    if (const auto* textEntered = event.getIf<sf::Event::TextEntered>())
        textInput.push_back(textEntered->unicode);
}

InputState KeyboardInput::GetState()
{
    const bool left = sf::Keyboard::isKeyPressed(
        ToSfmlKey(bindings.Get(ControlAction::MoveLeft)));
    const bool right = sf::Keyboard::isKeyPressed(
        ToSfmlKey(bindings.Get(ControlAction::MoveRight)));

    const InputState state{
        .horizontalMovement = static_cast<float>(right) - static_cast<float>(left),
        .anvilHeld = sf::Keyboard::isKeyPressed(
            ToSfmlKey(bindings.Get(ControlAction::UseAnvil))),
        .pausePressed = pausePressed,
        .menuUpPressed = menuUpPressed,
        .menuDownPressed = menuDownPressed,
        .menuConfirmPressed = menuConfirmPressed,
        .menuBackPressed = menuBackPressed,
        .backspacePressed = backspacePressed,
        .keyPressed = keyPressed,
        .textInput = std::move(textInput)
    };

    pausePressed = false;
    menuUpPressed = false;
    menuDownPressed = false;
    menuConfirmPressed = false;
    menuBackPressed = false;
    backspacePressed = false;
    keyPressed.reset();
    textInput.clear();
    return state;
}
