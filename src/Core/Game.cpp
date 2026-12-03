module;
module Game;

import Backdrop;

/**
 * @copydoc Game::Game(float, float, IScoreStorage&)
 * @details The width is forwarded to the player, while the height is retained for camera
 *          tracking. Platform and player positions remain in world coordinates.
 */
Game::Game(
    const float windowWidth,
    const float windowHeight,
    IScoreStorage& scoreStorage)
:
      levelGenerator(windowWidth, windowHeight),
      enemyManager(windowWidth, windowHeight),
      bonusLevel(windowWidth, windowHeight),
      scoreStorage(scoreStorage),
      player(windowWidth, 540.f),
      runStartPlayerY(player.GetBounds().position.y),
      windowWidth(windowWidth),
      windowHeight(windowHeight)
{
    ResetGame();
}

/**
 * @copydoc Game::ResetGame()
 */
void Game::ResetGame()
{
    constexpr float startPlatformTop = 540.f;

    levelGenerator.Reset();
    enemyManager.Reset();
    player = Player(windowWidth, startPlatformTop);
    runStartPlayerY = player.GetBounds().position.y;
    scoreAtRunStart = 0.f;
    maximumRiseThisRun = 0.f;
    maximumHeight = 0.f;
    retryCount = 0;
    luck = 0.f;
    bonusLevelLuckBonus = 0.f;
    cameraOffset = 0.f;
    horizontalCameraOffset = 0.f;
    savedNormalPlayer.reset();
    bonusLevelActive = false;
    bonusAnnouncementElapsed = 0.f;
    mustLeaveDoor = false;
    gameOverMenu.Reset();
    isGameOver = false;
    isPaused = false;
    EnableMovements();
    levelGenerator.Generate(cameraOffset, maximumHeight, GetEffectiveLuck());
}

void Game::DisableMovements()
{
    movementsEnabled = false;
    player.SetRed(true);
}

void Game::EnableMovements()
{
    movementsEnabled = true;
    player.SetRed(false);
}

void Game::LandOnPlatforms(
    const Rectangle previousBounds,
    const Rectangle currentBounds,
    const std::vector<Platform>& platforms,
    const bool anvilHeld)
{
    if (!movementsEnabled || player.IsDead() || !player.IsFalling())
        return;

    const float previousBottom = previousBounds.position.y + previousBounds.size.y;
    const float currentBottom = currentBounds.position.y + currentBounds.size.y;
    for (const auto& platform : platforms)
    {
        const auto previousPlatformBounds = platform.GetPreviousBounds();
        const auto platformBounds = platform.GetBounds();
        const float platformRight = platformBounds.position.x + platformBounds.size.x;
        const float playerRight = currentBounds.position.x + currentBounds.size.x;
        const bool overlapsHorizontally =
            currentBounds.position.x < platformRight &&
            playerRight > platformBounds.position.x;
        const bool crossesPlatformTop =
            previousBottom <= previousPlatformBounds.position.y &&
            currentBottom >= platformBounds.position.y;

        if (overlapsHorizontally && crossesPlatformTop)
        {
            player.LandOn(platformBounds.position.y, anvilHeld);
            break;
        }
    }
}

bool Game::TouchesDoor(const Rectangle playerBounds) const
{
    return std::ranges::any_of(
        levelGenerator.GetPlatforms(),
        [playerBounds](const Platform& platform)
        {
            return platform.TouchesDoor(playerBounds);
        });
}

float Game::GetEffectiveLuck() const
{
    constexpr float maximumLuck = 1.f;
    return std::min(luck + bonusLevelLuckBonus, maximumLuck);
}

void Game::EnterBonusLevel()
{
    constexpr float bonusLevelLuckIncrease = 0.25f;
    bonusLevelLuckBonus = bonusLevelLuckIncrease;
    savedNormalPlayer = player;

    // les niveaux bonus ont un trèfle à 4 feuilles
    bonusLevel.Start(std::make_unique<Item>(ItemType::FourLeafClover, Vector2{}));
    bonusLevelActive = true;
    bonusAnnouncementElapsed = 0.f;

    player.SetHorizontalMovementBounds(0.f, bonusLevel.GetWorldWidth());
    const auto startPlatform = bonusLevel.GetPlatforms().front().GetBounds();
    player.RespawnOnPlatform(
        startPlatform.position.x + startPlatform.size.x / 2.f,
        startPlatform.position.y
    );
    horizontalCameraOffset = 0.f;
    mustLeaveDoor = false;
}

void Game::ExitBonusLevel()
{
    bonusLevelActive = false;
    bonusLevelLuckBonus = 0.f;
    if (savedNormalPlayer)
    {
        savedNormalPlayer->GetStatusEffects() = player.GetStatusEffects();
        player = *savedNormalPlayer;
    }
    savedNormalPlayer.reset();
    horizontalCameraOffset = 0.f;
    mustLeaveDoor = true;
    player.StartTemporaryInvincibility();
    EnableMovements();
}

void Game::HandleEnemyCollisions(const Rectangle playerBounds)
{
    if (player.IsInvincible())
        return;

    const float playerCenterX = playerBounds.position.x + playerBounds.size.x / 2.f;
    for (auto& enemy : enemyManager.GetEnemies())
    {
        const auto enemyBounds = enemy->GetBounds();
        const float enemyRight = enemyBounds.position.x + enemyBounds.size.x;
        const float enemyBottom = enemyBounds.position.y + enemyBounds.size.y;
        const float playerRight = playerBounds.position.x + playerBounds.size.x;
        const float playerBottom = playerBounds.position.y + playerBounds.size.y;
        const bool intersects =
            enemyBounds.position.x < playerRight &&
            enemyRight > playerBounds.position.x &&
            enemyBounds.position.y < playerBottom &&
            enemyBottom > playerBounds.position.y;

        if (intersects && !enemy->HasHitPlayer())
        {
            if (enemy->IsLethal())
            {
                player.Kill();
                DisableMovements();
            }
            else
            {
                const float enemyCenterX = enemyBounds.position.x + enemyBounds.size.x / 2.f;
                player.ApplyHorizontalKnockback(playerCenterX < enemyCenterX ? -1.f : 1.f);
            }
            enemy->MarkHitPlayer();
        }
    }
}

/**
 * Advances gameplay and manages the shared player movement for either level.
 */
bool Game::Update(const float deltaTime, const InputState input)
{
    if (isGameOver)
    {
        switch (gameOverMenu.Update(input, retryCount))
        {
        case GameOverMenuAction::None:
            break;
        case GameOverMenuAction::SaveScore:
            if (const auto result = scoreStorage.AppendScore(
                    gameOverMenu.GetPlayerName(),
                    static_cast<int>(maximumHeight));
                result)
            {
                gameOverMenu.SetSaveResult(true, "Score saved to scores.csv");
                ResetGame();
                return true;
            }
            else
            {
                gameOverMenu.SetSaveResult(false, result.error());
            }
            break;
        case GameOverMenuAction::Continue:
            Continue();
            break;
        case GameOverMenuAction::Restart:
            Restart();
            break;
        case GameOverMenuAction::BackToMenu:
            ResetGame();
            return true;
        }
        return false;
    }

    if (isPaused)
        return false;

    const auto previousBounds = player.GetBounds();
    auto playerInput = input;
    if (!movementsEnabled)
        playerInput.horizontalMovement = 0.f;
    player.update(deltaTime, playerInput);
    const auto currentBounds = player.GetBounds();

    if (bonusLevelActive)
    {
        UpdateBonusLevel(deltaTime, previousBounds, currentBounds, input.anvilHeld);
        return false;
    }

    UpdateNormalLevel(deltaTime, previousBounds, currentBounds, input.anvilHeld);
    return false;
}

void Game::UpdateBonusLevel(
    const float deltaTime,
    const Rectangle previousBounds,
    const Rectangle currentBounds,
    const bool anvilHeld)
{
    bonusAnnouncementElapsed += deltaTime;
    bonusLevel.Update(deltaTime);
    if (movementsEnabled &&
        !player.GetStatusEffects().IsActive(StatusEffect::Invincibility) &&
        bonusLevel.IsPlayerTouchingSpikes(player.GetBounds()))
    {
        DisableMovements();
    }

    LandOnPlatforms(previousBounds, currentBounds, bonusLevel.GetPlatforms(), anvilHeld);
    if (const auto item = bonusLevel.TryCollectItem(player.GetBounds()))
        item->OnPickedUp(*this);

    if (player.GetBounds().position.y > windowHeight)
    {
        ExitBonusLevel();
        return;
    }

    horizontalCameraOffset = std::max(
        horizontalCameraOffset,
        player.GetBounds().position.x - windowWidth * 0.6f);
}

/**
 * @details Raises the camera when the player's top reaches the upper 35 percent of the
 *          window. Keeping the largest offset prevents the view from moving down.
 */
void Game::UpdateNormalLevel(
    const float deltaTime,
    const Rectangle previousBounds,
    const Rectangle currentBounds,
    const bool anvilHeld)
{
    if (mustLeaveDoor && !TouchesDoor(player.GetBounds()))
        mustLeaveDoor = false;

    if (const float desiredOffset = windowHeight * 0.35f - player.GetBounds().position.y; desiredOffset > cameraOffset)
        cameraOffset = desiredOffset;

    maximumRiseThisRun = std::max(
        maximumRiseThisRun,
        runStartPlayerY - player.GetBounds().position.y);
    maximumHeight = scoreAtRunStart + maximumRiseThisRun;

    if (!mustLeaveDoor && levelGenerator.RemoveTouchedDoor(player.GetBounds()))
    {
        EnterBonusLevel();
        return;
    }

    // à partir d'une certaine hauteur aléatoire, on fait apparaître des plateformes mobiles
    if (maximumHeight >= std::clamp(maximumHeight, 1500.f, 2000.f))
    {
        levelGenerator.EnableMovingPlatforms();
    }
    levelGenerator.Update(deltaTime);
    LandOnPlatforms(previousBounds, currentBounds, levelGenerator.GetPlatforms(), anvilHeld);
    if (const auto item = levelGenerator.TryCollectItem(player.GetBounds()))
        item->OnPickedUp(*this);

    // si le joueur tombe en dehors de la caméra, c'est perdu
    if (player.GetBounds().position.y > windowHeight - cameraOffset)
    {
        luck = 0.f;
        isGameOver = true;
        DisableMovements();
        return;
    }

    const auto playerBounds = player.GetBounds();
    const Vector2 birdTargetPosition{
        playerBounds.position.x + playerBounds.size.x / 2.f,
        playerBounds.position.y - 80.f
    };
    const auto previousPlatformCount = levelGenerator.GetPlatforms().size();
    levelGenerator.Generate(cameraOffset, maximumHeight, GetEffectiveLuck());
    const auto& platforms = levelGenerator.GetPlatforms();
    const auto newPlatforms =
        std::span<const Platform>{platforms}.subspan(previousPlatformCount);
    enemyManager.Update(
        deltaTime,
        maximumHeight,
        cameraOffset,
        birdTargetPosition,
        newPlatforms,
        GetEffectiveLuck());
    HandleEnemyCollisions(playerBounds);
    levelGenerator.RemoveBelowCamera(cameraOffset);
    enemyManager.RemoveBelowCamera(cameraOffset);
}

/**
 * @copydoc Game::Restart()
 */
void Game::Restart()
{
    if (isGameOver)
        ResetGame();
}

/**
 * @copydoc Game::TogglePause()
 */
void Game::TogglePause()
{
    if (!isGameOver)
        isPaused = !isPaused;
}

/**
 * @copydoc Game::Continue()
 */
void Game::Continue()
{
    if (isGameOver && retryCount > 0)
    {
        const Platform* lowestSafeStationaryPlatform = nullptr;
        const Platform* lowestSafePlatform = nullptr;
        for (const auto& platform : levelGenerator.GetPlatforms())
        {
            if (enemyManager.HasBadBunnyOnPlatform(platform.GetBounds()))
                continue;

            if (lowestSafePlatform == nullptr ||
                platform.GetBounds().position.y >
                    lowestSafePlatform->GetBounds().position.y)
            {
                lowestSafePlatform = &platform;
            }

            if (!platform.IsMoving() &&
                (lowestSafeStationaryPlatform == nullptr ||
                 platform.GetBounds().position.y >
                     lowestSafeStationaryPlatform->GetBounds().position.y))
            {
                lowestSafeStationaryPlatform = &platform;
            }
        }

        const Platform* respawnPlatform =
            lowestSafeStationaryPlatform != nullptr
                ? lowestSafeStationaryPlatform
                : lowestSafePlatform;
        if (respawnPlatform == nullptr)
            return;

        const auto platformBounds = respawnPlatform->GetBounds();
        --retryCount;
        player.GetStatusEffects().Clear();
        player.RespawnOnPlatform(
            platformBounds.position.x + platformBounds.size.x / 2.f,
            platformBounds.position.y);
        player.StartTemporaryInvincibility();
        runStartPlayerY = player.GetBounds().position.y;
        scoreAtRunStart = maximumHeight;
        maximumRiseThisRun = 0.f;
        gameOverMenu.Reset();
        isGameOver = false;
        EnableMovements();
    }
}

/**
 * @copydoc Game::ApplyItemEffect(ItemEffect, std::optional<float>)
 */
void Game::ApplyItemEffect(
    const ItemEffect effect,
    const std::optional<float> durationSeconds)
{
    switch (effect)
    {
    case ItemEffect::GrantRetry:
        ++retryCount;
        break;
    case ItemEffect::JumpBoost:
        if (!durationSeconds)
            throw std::invalid_argument("Jump boost item requires an effect duration.");
        player.GetStatusEffects().Activate(StatusEffect::JumpBoost, *durationSeconds);
        break;
    case ItemEffect::SuppressJump:
        if (!durationSeconds)
            throw std::invalid_argument("Anvil item requires an effect duration.");
        player.GetStatusEffects().Activate(StatusEffect::Anvil, *durationSeconds);
        break;
    case ItemEffect::GrantInvincibility:
        if (!durationSeconds)
            throw std::invalid_argument("Yellow star item requires an effect duration.");
        player.GetStatusEffects().Activate(StatusEffect::Invincibility, *durationSeconds);
        break;
    case ItemEffect::IncreaseLuck:
    {
        constexpr float luckPerClover = 0.2f;
        constexpr float maximumLuck = 1.f;
        luck = std::min(luck + luckPerClover, maximumLuck);
        break;
    }
    }
}

bool Game::IsBonusLevelActive() const
{
    return bonusLevelActive;
}

/**
 * @copydoc Game::Draw(Renderer&) const
 */
void Game::Draw(Renderer& renderer) const
{
    renderer.SetWorldCameraOffset(
        bonusLevelActive ? 0.f : cameraOffset,
        horizontalCameraOffset);

    if (bonusLevelActive)
    {
        Backdrop::DrawRainbow(
            renderer,
            windowWidth,
            windowHeight,
            horizontalCameraOffset);
        bonusLevel.Draw(renderer);
    }
    else
    {
        Backdrop::DrawBeanstalk(renderer, windowWidth, windowHeight, cameraOffset);
        for (const auto& platform : levelGenerator.GetPlatforms())
            platform.Draw(renderer);
        levelGenerator.DrawItems(renderer);
        enemyManager.Draw(renderer);
    }
    player.Draw(renderer);

    renderer.SetWorldCameraOffset(0.f, 0.f);
    const auto scoreText = "Score : " + std::to_string(static_cast<int>(maximumHeight));
    const auto [scoreWidth, scoreHeight] = renderer.MeasureText(scoreText, 24);
    renderer.DrawText(
        scoreText,
        {windowWidth - scoreWidth - 16.f, 16.f},
        24,
        {0, 0, 0});

    if (bonusLevelActive)
    {
        constexpr std::string_view bonusText = "BONUS";
        constexpr unsigned int bonusTextSize = 48;
        const auto [bonusTextWidth, bonusTextHeight] =
            renderer.MeasureText(bonusText, bonusTextSize);
        renderer.RenderFlashText(
            bonusText,
            bonusAnnouncementElapsed,
            3.f,
            0.25f,
            {(windowWidth - bonusTextWidth) / 2.f, (windowHeight - bonusTextHeight) / 2.f},
            bonusTextSize,
            {255, 230, 80});
    }

    for (std::size_t retry = 0; retry < retryCount; ++retry)
    {
        Item heart{ItemType::Heart, {16.f + static_cast<float>(retry) * 24.f, 16.f}};
        heart.Draw(renderer);
    }

    const auto& statusEffects = player.GetStatusEffects();
    if (statusEffects.IsActive(StatusEffect::JumpBoost))
    {
        renderer.RenderBar(
            statusEffects.GetRemaining(StatusEffect::JumpBoost) /
                statusEffects.GetDuration(StatusEffect::JumpBoost),
            {.red = 145, .green = 55, .blue = 210},
            "Jump Boost",
            {.x = 16.f, .y = 48.f}
        );
    }

    if (statusEffects.IsActive(StatusEffect::Anvil))
    {
        renderer.RenderBar(
            statusEffects.GetRemaining(StatusEffect::Anvil) /
                statusEffects.GetDuration(StatusEffect::Anvil),
            {.red = 90, .green = 100, .blue = 110},
            "Hold Space: Anvil",
            {.x = 16.f, .y = 84.f}
        );
    }

    if (statusEffects.IsActive(StatusEffect::Invincibility))
    {
        renderer.RenderBar(
            statusEffects.GetRemaining(StatusEffect::Invincibility) /
                statusEffects.GetDuration(StatusEffect::Invincibility),
            {.red = 255, .green = 215, .blue = 0},
            "Invincibility",
            {.x = 16.f, .y = 120.f}
        );
    }

    if (isGameOver)
    {
        gameOverMenu.Draw(
            renderer,
            windowWidth,
            windowHeight,
            static_cast<int>(maximumHeight),
            retryCount);
    }

    if (isPaused)
    {
        constexpr std::string_view pausedText = "Paused\nPress P to Resume";
        const auto [pausedWidth, pausedHeight] = renderer.MeasureText(pausedText, 32);
        renderer.DrawText(
            pausedText,
            {(windowWidth - pausedWidth) / 2.f, (windowHeight - pausedHeight) / 2.f},
            32,
            {0, 0, 0});
    }
}
