export module MainMenu;

import std;
import Renderer;
import Input;
import IScoreStorage;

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
        Scores,
        Options,
        Controls
    };

    float windowWidth;
    float windowHeight;
    Screen screen{Screen::Main};
    unsigned int selectedOption{};
    std::vector<std::pair<std::string, int>> scores;
    std::string scoreLoadError;

public:
    MainMenu(float windowWidth, float windowHeight, const IScoreStorage& scoreStorage);

    /// Updates the selected option and reports an action when confirmed.
    MainMenuAction Update(const InputState& input);

    /// Draws the title and menu options in screen space.
    void Draw(Renderer& renderer) const;
};
