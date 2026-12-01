module;

module Game;

/**
 * @copydoc Game::Game(float, float)
 * @details The width is forwarded to the player, while the height is retained for camera
 *          tracking. Platform and player positions remain in world coordinates.
 */
Game::Game(const float windowWidth, const float windowHeight)
:
      levelGenerator(windowWidth, windowHeight),
      enemyManager(windowWidth, windowHeight),
      bonusLevel(windowWidth),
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
    cameraOffset = 0.f;
    horizontalCameraOffset = 0.f;
    savedNormalPlayer.reset();
    bonusLevelActive = false;
    jumpBoostCollectedInBonusLevel = false;
    anvilCollectedInBonusLevel = false;
    bonusAnnouncementElapsed = 0.f;
    mustLeaveDoor = false;
    isGameOver = false;
    levelGenerator.Generate(cameraOffset, maximumHeight);
}

void Game::LandOnPlatforms(
    const Rectangle previousBounds,
    const Rectangle currentBounds,
    const std::vector<Platform>& platforms)
{
    if (player.IsDead() || !player.IsFalling())
        return;

    const float previousBottom = previousBounds.position.y + previousBounds.size.y;
    const float currentBottom = currentBounds.position.y + currentBounds.size.y;
    for (const auto& platform : platforms)
    {
        const auto platformBounds = platform.GetBounds();
        const float platformRight = platformBounds.position.x + platformBounds.size.x;
        const float playerRight = currentBounds.position.x + currentBounds.size.x;
        const bool overlapsHorizontally =
            currentBounds.position.x < platformRight &&
            playerRight > platformBounds.position.x;
        const bool crossesPlatformTop =
            previousBottom <= platformBounds.position.y &&
            currentBottom >= platformBounds.position.y;

        if (overlapsHorizontally && crossesPlatformTop)
        {
            player.LandOn(platformBounds.position.y);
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

void Game::EnterBonusLevel()
{
    savedNormalPlayer = player;
    const auto itemDefinitions = GetItemDefinitions();
    std::vector<double> weights;
    weights.reserve(itemDefinitions.size());
    for (const auto& definition : itemDefinitions)
        weights.push_back(definition.rarityCoefficient);

    std::discrete_distribution<std::size_t> itemDistribution(
        weights.begin(),
        weights.end());
    const auto& endItemDefinition = itemDefinitions[itemDistribution(randomEngine)];
    bonusLevel.Start(std::make_unique<Item>(endItemDefinition.type, Vector2{}));
    bonusLevelActive = true;
    jumpBoostCollectedInBonusLevel = false;
    anvilCollectedInBonusLevel = false;
    bonusAnnouncementElapsed = 0.f;
    player.SetHorizontalMovementBounds(0.f, bonusLevel.GetWorldWidth());
    const auto startPlatform = bonusLevel.GetPlatforms().front().GetBounds();
    player.RespawnOnPlatform(
        startPlatform.position.x + startPlatform.size.x / 2.f,
        startPlatform.position.y);
    horizontalCameraOffset = 0.f;
    mustLeaveDoor = false;
}

void Game::ExitBonusLevel()
{
    bonusLevelActive = false;
    if (savedNormalPlayer)
    {
        if (jumpBoostCollectedInBonusLevel)
        {
            savedNormalPlayer->SetJumpBoostTimer(
                player.GetJumpBoostRemaining(),
                player.GetJumpBoostDuration());
        }
        if (anvilCollectedInBonusLevel)
        {
            savedNormalPlayer->SetAnvilTimer(
                player.GetAnvilRemaining(),
                player.GetAnvilDuration());
        }
        player = *savedNormalPlayer;
    }
    savedNormalPlayer.reset();
    jumpBoostCollectedInBonusLevel = false;
    anvilCollectedInBonusLevel = false;
    horizontalCameraOffset = 0.f;
    mustLeaveDoor = true;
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
 * @copydoc Game::Update(float)
 * @details The camera offset is raised when the player's top reaches the upper 35 percent
 *          of the window. Keeping the largest offset prevents the view from moving down.
 */
void Game::Update(const float deltaTime)
{
    if (isGameOver)
        return;

    const auto previousBounds = player.GetBounds();
    player.update(deltaTime);
    const auto currentBounds = player.GetBounds();

    if (bonusLevelActive)
    {
        bonusAnnouncementElapsed += deltaTime;
        LandOnPlatforms(previousBounds, currentBounds, bonusLevel.GetPlatforms());
        bonusLevel.Update(deltaTime);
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
        return;
    }

    LandOnPlatforms(previousBounds, currentBounds, levelGenerator.GetPlatforms());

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
    if (const auto item = levelGenerator.TryCollectItem(player.GetBounds()))
        item->OnPickedUp(*this);

    // si le joueur tombe en dehors de la caméra, c'est perdu
    if (player.GetBounds().position.y > windowHeight - cameraOffset)
    {
        isGameOver = true;
        return;
    }

    const auto playerBounds = player.GetBounds();
    const Vector2 birdTargetPosition{
        playerBounds.position.x + playerBounds.size.x / 2.f,
        playerBounds.position.y - 80.f
    };
    const auto previousPlatformCount = levelGenerator.GetPlatforms().size();
    levelGenerator.Generate(cameraOffset, maximumHeight);
    const auto& platforms = levelGenerator.GetPlatforms();
    const auto newPlatforms =
        std::span<const Platform>{platforms}.subspan(previousPlatformCount);
    enemyManager.Update(
        deltaTime,
        maximumHeight,
        cameraOffset,
        birdTargetPosition,
        newPlatforms);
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
        player.RespawnOnPlatform(
            platformBounds.position.x + platformBounds.size.x / 2.f,
            platformBounds.position.y);
        player.StartTemporaryInvincibility();
        runStartPlayerY = player.GetBounds().position.y;
        scoreAtRunStart = maximumHeight;
        maximumRiseThisRun = 0.f;
        isGameOver = false;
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
        player.StartJumpBoost(*durationSeconds);
        if (bonusLevelActive)
            jumpBoostCollectedInBonusLevel = true;
        break;
    case ItemEffect::SuppressJump:
        if (!durationSeconds)
            throw std::invalid_argument("Anvil item requires an effect duration.");
        player.StartAnvil(*durationSeconds);
        if (bonusLevelActive)
            anvilCollectedInBonusLevel = true;
        break;
    }
}

Color Game::GetBackgroundColor() const
{
    return bonusLevelActive
        ? Color{170, 75, 75}
        : Color{135, 206, 235};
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
        bonusLevel.Draw(renderer);
    else
    {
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

    constexpr float bonusAnnouncementDuration = 3.f;
    constexpr float bonusFlashInterval = 0.25f;
    if (bonusLevelActive && bonusAnnouncementElapsed < bonusAnnouncementDuration &&
        static_cast<unsigned int>(bonusAnnouncementElapsed / bonusFlashInterval) % 2 == 0)
    {
        constexpr std::string_view bonusText = "BONUS";
        constexpr unsigned int bonusTextSize = 48;
        const auto [bonusTextWidth, bonusTextHeight] =
            renderer.MeasureText(bonusText, bonusTextSize);
        renderer.DrawText(
            bonusText,
            {(windowWidth - bonusTextWidth) / 2.f, (windowHeight - bonusTextHeight) / 2.f},
            bonusTextSize,
            {255, 230, 80});
    }

    const auto retryText = "Retry: " + std::to_string(retryCount);
    renderer.DrawText(retryText, {16.f, 16.f}, 24, {0, 0, 0});

    if (player.GetJumpBoostRemaining() > 0.f)
    {
        constexpr float barX = 16.f;
        constexpr float barY = 48.f;
        constexpr float barWidth = 160.f;
        constexpr float barHeight = 12.f;
        const float remainingWidth = barWidth *
            std::clamp(
                player.GetJumpBoostRemaining() / player.GetJumpBoostDuration(),
                0.f,
                1.f);
        renderer.DrawRectangle(
            {{barX, barY}, {barWidth, barHeight}},
            {55, 45, 65});
        renderer.DrawRectangle(
            {{barX, barY}, {remainingWidth, barHeight}},
            {145, 55, 210});
        renderer.DrawText("Jump Boost", {barX, barY + 14.f}, 16, {75, 30, 100});
    }

    if (player.GetAnvilRemaining() > 0.f)
    {
        constexpr float barX = 16.f;
        constexpr float barY = 84.f;
        constexpr float barWidth = 160.f;
        constexpr float barHeight = 12.f;
        const float remainingWidth = barWidth *
            std::clamp(
                player.GetAnvilRemaining() / player.GetAnvilDuration(),
                0.f,
                1.f);
        renderer.DrawRectangle(
            {{barX, barY}, {barWidth, barHeight}},
            {55, 45, 65});
        renderer.DrawRectangle(
            {{barX, barY}, {remainingWidth, barHeight}},
            {90, 100, 110});
        renderer.DrawText("Hold Space: Anvil", {barX, barY + 14.f}, 16, {60, 65, 75});
    }

    if (isGameOver)
    {
        const auto gameOverText =
            "Game Over\nFinal Score: " +
            std::to_string(static_cast<int>(maximumHeight)) +
            (retryCount > 0
                ? "\nPress C to Continue\nPress R to Restart"
                : "\nPress R to Restart");
        const auto [gameOverWidth, gameOverHeight] = renderer.MeasureText(gameOverText, 32);
        renderer.DrawText(
            gameOverText,
            {(windowWidth - gameOverWidth) / 2.f, (windowHeight - gameOverHeight) / 2.f},
            32,
            {0, 0, 0});
    }
}
