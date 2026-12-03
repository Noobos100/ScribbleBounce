module;
#include <SFML/Window/Event.hpp>

export module KeyboardInput;

import std;
import Input;

export class KeyboardInput final : public InputProvider
{
    bool pausePressed{};
    bool menuUpPressed{};
    bool menuDownPressed{};
    bool menuConfirmPressed{};
    bool menuBackPressed{};
    bool backspacePressed{};
    std::u32string textInput;

public:
    void ProcessEvent(const sf::Event& event);
    InputState GetState() override;
};
