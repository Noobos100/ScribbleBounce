
#include <SFML/Graphics.hpp>
import std;
import Backdrop;
import Game;
import Input;
import KeyboardInput;
import ControlBindings;
import SfmlRenderer;
import MainMenu;
import ScoreStorage;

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
    ScoreStorage scoreStorage;
    ControlBindings controlBindings;
    std::string controlsLoadError;
    if (const auto result = controlBindings.Load(); !result)
        controlsLoadError = result.error();
    Game game(static_cast<float>(width), static_cast<float>(height), scoreStorage);
    MainMenu mainMenu(
        static_cast<float>(width),
        static_cast<float>(height),
        scoreStorage,
        controlBindings,
        controlsLoadError);
    bool gameStarted = false;
    KeyboardInput keyboardInput(controlBindings);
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
        const float deltaTime = clock.restart().asSeconds();
        if (!gameStarted)
        {
            switch (mainMenu.Update(input))
            {
            case MainMenuAction::Start:
                gameStarted = true;
                break;
            case MainMenuAction::Exit:
                window.close();
                break;
            case MainMenuAction::None:
                break;
            }
        }
        else
        {
            if (input.pausePressed)
                game.TogglePause();

            if (game.Update(deltaTime, input))
            {
                gameStarted = false;
                mainMenu = MainMenu(
                    static_cast<float>(width),
                    static_cast<float>(height),
                    scoreStorage,
                    controlBindings,
                    controlsLoadError);
            }
        }

        if (!window.isOpen())
            continue;

        // Affichage
        if (gameStarted)
        {
            renderer.Clear(Backdrop::GetBackgroundColor(game.IsBonusLevelActive()));
            game.Draw(renderer);
        }
        else
        {
            renderer.Clear({135, 206, 235});
            renderer.SetWorldCameraOffset(0.f, 0.f);
            mainMenu.Draw(renderer);
        }
        renderer.Display();
    }

    return 0;
}
