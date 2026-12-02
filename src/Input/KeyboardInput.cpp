module;
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

module KeyboardInput;

void KeyboardInput::ProcessEvent(const sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        switch (keyPressed->code)
        {
        case sf::Keyboard::Key::R:
            restartPressed = true;
            break;
        case sf::Keyboard::Key::C:
            continuePressed = true;
            break;
        case sf::Keyboard::Key::P:
            pausePressed = true;
            break;
        default:
            break;
        }
    }
}

InputState KeyboardInput::GetState()
{
    const bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    const bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

    const InputState state{
        .horizontalMovement = static_cast<float>(right) - static_cast<float>(left),
        .anvilHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space),
        .restartPressed = restartPressed,
        .continuePressed = continuePressed,
        .pausePressed = pausePressed
    };

    restartPressed = false;
    continuePressed = false;
    pausePressed = false;
    return state;
}
