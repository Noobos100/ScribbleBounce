export module MainMenu;

import std;
import Renderer;
import Input;

export enum class MainMenuAction
{
    None,
    Start,
    Exit
};

/// Displays the title screen and translates menu input into application actions.
export class MainMenu
{
    enum class Screen
    {
        Main,
        Tutorial,
        Options,
        Controls
    };

    float windowWidth;
    float windowHeight;
    Screen screen{Screen::Main};
    unsigned int selectedOption{};

public:
    MainMenu(float windowWidth, float windowHeight);

    /// Updates the selected option and reports an action when confirmed.
    MainMenuAction Update(InputState input);

    /// Draws the title and menu options in screen space.
    void Draw(Renderer& renderer) const;
};
