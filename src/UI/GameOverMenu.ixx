export module GameOverMenu;

import std;
import Input;
import Renderer;

export enum class GameOverMenuAction
{
    None,
    SaveScore,
    Continue,
    Restart,
    BackToMenu
};

/// Handles game-over choices, score-name entry, and the game-over presentation.
export class GameOverMenu
{
    enum class Screen
    {
        GameOver,
        SaveScore
    };

    Screen screen{Screen::GameOver};
    unsigned int selectedOption{};
    std::string playerName;
    std::string saveMessage;
    float saveSuccessTimeRemaining{};
    bool scoreSaved{};

public:
    /// Updates the selected option and reports a requested game action.
    GameOverMenuAction Update(
        const InputState& input,
        unsigned int remainingContinues,
        float deltaTime);

    /// Returns the current name entered for the score.
    const std::string& GetPlayerName() const;

    /// Displays whether score persistence succeeded and its status message.
    void SetSaveResult(bool saved, std::string message);

    /// Clears entered text, selection, and score-save status for a fresh run.
    void Reset();

    /// Draws the game-over screen or the score-name entry screen.
    void Draw(
        Renderer& renderer,
        float windowWidth,
        float windowHeight,
        int score,
        unsigned int remainingContinues) const;
};
