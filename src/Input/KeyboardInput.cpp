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
        case sf::Keyboard::Key::P:
            pausePressed = true;
            break;
        case sf::Keyboard::Key::Up:
            menuUpPressed = true;
            break;
        case sf::Keyboard::Key::Down:
            menuDownPressed = true;
            break;
        case sf::Keyboard::Key::Enter:
            menuConfirmPressed = true;
            break;
        case sf::Keyboard::Key::Escape:
            menuBackPressed = true;
            break;
        case sf::Keyboard::Key::Backspace:
            backspacePressed = true;
            break;
        default:
            break;
        }
    }

    if (const auto* textEntered = event.getIf<sf::Event::TextEntered>())
        textInput.push_back(textEntered->unicode);
}

InputState KeyboardInput::GetState()
{
    const bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    const bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

    const InputState state{
        .horizontalMovement = static_cast<float>(right) - static_cast<float>(left),
        .anvilHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space),
        .pausePressed = pausePressed,
        .menuUpPressed = menuUpPressed,
        .menuDownPressed = menuDownPressed,
        .menuConfirmPressed = menuConfirmPressed,
        .menuBackPressed = menuBackPressed,
        .backspacePressed = backspacePressed,
        .textInput = std::move(textInput)
    };

    pausePressed = false;
    menuUpPressed = false;
    menuDownPressed = false;
    menuConfirmPressed = false;
    menuBackPressed = false;
    backspacePressed = false;
    textInput.clear();
    return state;
}
