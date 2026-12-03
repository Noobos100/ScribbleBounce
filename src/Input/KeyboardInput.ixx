module;
#include <SFML/Window/Event.hpp>

export module KeyboardInput;

import std;
import Input;
import ControlBindings;

export class KeyboardInput final : public InputProvider
{
    ControlBindings& bindings;
    bool pausePressed{};
    bool menuUpPressed{};
    bool menuDownPressed{};
    bool menuConfirmPressed{};
    bool menuBackPressed{};
    bool backspacePressed{};
    std::optional<KeyboardKey> keyPressed;
    std::u32string textInput;

public:
    explicit KeyboardInput(ControlBindings& bindings);
    void ProcessEvent(const sf::Event& event);
    InputState GetState() override;
};
