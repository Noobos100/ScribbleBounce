module;
export module Game;

import std;
import Renderer;
import Input;
import Platform;
import Player;
import Item;
import LevelGenerator;
import EnemyManager;
import BonusLevel;
import StatusEffects;
import GameOverMenu;
import IScoreStorage;

/// Coordinates gameplay, platform collisions, and the upward-following camera.
export class Game : public ItemPickupHandler
{
    LevelGenerator levelGenerator;
    EnemyManager enemyManager;
    BonusLevel bonusLevel;
    IScoreStorage& scoreStorage;
    Player player;
    /// Player's top edge when the current scoring run segment began.
    float runStartPlayerY;
    /// Score already accumulated before the current scoring run segment.
    float scoreAtRunStart{};
    /// Greatest upward distance reached within the current scoring run segment.
    float maximumRiseThisRun{};
    /// Greatest upward distance reached from the starting position, in world units.
    float maximumHeight{};
    /// Number of continues available after falling.
    unsigned int retryCount{};
    /// Run-wide luck from clover pickups, bounded between zero and one.
    float luck{};
    /// Temporary luck bonus active only while traversing the bonus level.
    float bonusLevelLuckBonus{};
    /// True after the player falls below the visible world area.
    bool isGameOver{};
    /// True while player and gameplay movement is enabled.
    bool movementsEnabled{};
    /// True while gameplay updates are suspended.
    bool isPaused{};
    /// Window width in world units, used to keep generated platforms on screen.
    float windowWidth;
    /// Window height in SFML world-coordinate units, used to place the camera threshold.
    float windowHeight;
    /// Upward camera displacement in world-coordinate units; only increases during play.
    float cameraOffset{};
    /// Rightward camera displacement used only while scrolling through the bonus level.
    float horizontalCameraOffset{};
    std::optional<Player> savedNormalPlayer;
    std::mt19937 randomEngine{std::random_device{}()};
    bool bonusLevelActive{};
    float bonusAnnouncementElapsed{};
    /// Prevents immediately re-entering the same door after returning to the normal level.
    bool mustLeaveDoor{};
    GameOverMenu gameOverMenu;
    /// Resets the player, platforms, camera, and score for a new run.
    void ResetGame();
    void DisableMovements();
    void EnableMovements();
    void LandOnPlatforms(
        Rectangle previousBounds,
        Rectangle currentBounds,
        const std::vector<Platform>& platforms,
        bool anvilHeld);
    bool TouchesDoor(Rectangle playerBounds) const;
    float GetEffectiveLuck() const;
    void EnterBonusLevel();
    void ExitBonusLevel();
    void HandleEnemyCollisions(Rectangle playerBounds);
    void UpdateBonusLevel(
        float deltaTime,
        Rectangle previousBounds,
        Rectangle currentBounds,
        bool anvilHeld);
    void UpdateNormalLevel(
        float deltaTime,
        Rectangle previousBounds,
        Rectangle currentBounds,
        bool anvilHeld);

public:
    /**
     * Creates a game for the given window dimensions.
     *
     * The dimensions are floats to match SFML's floating-point world positions and view
     * coordinates. Although window pixel dimensions are usually integers, using floats
     * here avoids converting between coordinate types for player movement and camera math.
     *
     * @param windowWidth Window width in world-coordinate units; used for player bounds
     *                    and to keep generated platforms on screen.
     * @param windowHeight Window height in world-coordinate units; used to determine when
     *                     the camera should follow the player.
     * @param scoreStorage Storage used to load and save score records.
     */
    Game(float windowWidth, float windowHeight, IScoreStorage& scoreStorage);

    /// Updates gameplay until the player falls below the visible area.
    /// @param deltaTime Elapsed time in seconds since the previous update.
    /// @param input Current keyboard input state.
    /// @return True when the game-over menu requests a return to the main menu.
    bool Update(float deltaTime, const InputState& input = {});

    /// Starts a new run with a reset score after game over.
    void Restart();

    /// Toggles the paused state while a run is active.
    void TogglePause();

    /// Continues from the current platforms while preserving the score, if a retry is available.
    void Continue();

    /// Applies a collectible's effect to the current player.
    void ApplyItemEffect(
        ItemEffect effect,
        std::optional<float> durationSeconds) override;

    /// Reports whether the bonus level is currently active.
    bool IsBonusLevelActive() const;

    /// Draws the game and its screen-space UI through the renderer abstraction.
    void Draw(Renderer& renderer) const;
};
