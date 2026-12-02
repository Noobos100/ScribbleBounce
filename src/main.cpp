
#include <SFML/Graphics.hpp>
import std;
import Game;
import Input;
import KeyboardInput;
import SfmlRenderer;

int main()
{
    // Création et gestion de la fenêtre
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;

    sf::RenderWindow window(
        sf::VideoMode({width, height}),
        "ScribbleBounce"
    );

    window.setFramerateLimit(60);
    SfmlRenderer renderer(window);
    Game game(static_cast<float>(width), static_cast<float>(height));
    KeyboardInput keyboardInput;
    InputProvider& inputProvider = keyboardInput;

    sf::Clock clock;

    while (window.isOpen())
    {
        // Events s'il y en a
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            keyboardInput.ProcessEvent(*event);
        }

        const auto input = inputProvider.GetState();
        if (input.restartPressed)
            game.Restart();
        else if (input.continuePressed)
            game.Continue();
        else if (input.pausePressed)
            game.TogglePause();

        const float deltaTime = clock.restart().asSeconds();
        game.Update(deltaTime, input);

        // Affichage
        renderer.Clear(game.GetBackgroundColor());
        game.Draw(renderer);
        renderer.Display();
    }

    return 0;
}
