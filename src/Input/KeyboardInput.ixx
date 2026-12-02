module;
#include <SFML/Window/Event.hpp>

export module KeyboardInput;

import Input;

export class KeyboardInput final : public InputProvider
{
    bool restartPressed{};
    bool continuePressed{};
    bool pausePressed{};
    bool menuUpPressed{};
    bool menuDownPressed{};
    bool menuConfirmPressed{};
    bool menuBackPressed{};

public:
    void ProcessEvent(const sf::Event& event);
    InputState GetState() override;
};
