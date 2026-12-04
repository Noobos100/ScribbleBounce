module;

module GameOverMenu;

namespace
{
    std::string EncodeUtf8(const char32_t codePoint)
    {
        std::string encoded;
        if (codePoint <= 0x7F)
        {
            encoded.push_back(static_cast<char>(codePoint));
        }
        else if (codePoint <= 0x7FF)
        {
            encoded.push_back(static_cast<char>(0xC0 | (codePoint >> 6)));
            encoded.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        else if (codePoint <= 0xFFFF)
        {
            encoded.push_back(static_cast<char>(0xE0 | (codePoint >> 12)));
            encoded.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
            encoded.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        else if (codePoint <= 0x10FFFF)
        {
            encoded.push_back(static_cast<char>(0xF0 | (codePoint >> 18)));
            encoded.push_back(static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F)));
            encoded.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
            encoded.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        return encoded;
    }

    std::size_t CountUtf8CodePoints(const std::string_view value)
    {
        return static_cast<std::size_t>(std::ranges::count_if(
            value,
            [](const unsigned char byte)
            {
                return (byte & 0xC0) != 0x80;
            }));
    }

    void RemoveLastUtf8CodePoint(std::string& value)
    {
        if (value.empty())
            return;

        do
        {
            value.pop_back();
        }
        while (!value.empty() &&
               (static_cast<unsigned char>(value.back()) & 0xC0) == 0x80);
    }

    bool IsBlank(const std::string_view value)
    {
        return std::ranges::all_of(
            value,
            [](const unsigned char character)
            {
                return character == ' ' || character == '\t';
            });
    }
}

GameOverMenuAction GameOverMenu::Update(
    const InputState& input,
    const unsigned int remainingContinues,
    const float deltaTime)
{
    const bool canContinue = remainingContinues > 0;
    if (screen == Screen::SaveScore)
    {
        if (scoreSaved)
        {
            saveSuccessTimeRemaining -= std::max(deltaTime, 0.f);
            return saveSuccessTimeRemaining <= 0.f
                ? GameOverMenuAction::BackToMenu
                : GameOverMenuAction::None;
        }

        if (input.menuBackPressed)
        {
            screen = Screen::GameOver;
            selectedOption = canContinue ? 2 : 1;
            saveMessage.clear();
            return GameOverMenuAction::None;
        }

        if (input.menuUpPressed != input.menuDownPressed)
            selectedOption = selectedOption == 0 ? 1 : 0;

        if (selectedOption == 0 && !scoreSaved)
        {
            if (input.backspacePressed)
                RemoveLastUtf8CodePoint(playerName);

            for (const auto codePoint : input.textInput)
            {
                if (codePoint < U' ' || codePoint == 0x7F ||
                    (codePoint >= 0xD800 && codePoint <= 0xDFFF) ||
                    codePoint > 0x10FFFF)
                {
                    continue;
                }

                if (CountUtf8CodePoints(playerName) >= 20)
                    break;

                playerName += EncodeUtf8(codePoint);
            }
        }

        if (!input.menuConfirmPressed || selectedOption == 0)
            return GameOverMenuAction::None;

        if (IsBlank(playerName))
        {
            saveMessage = "Enter a name before saving.";
            return GameOverMenuAction::None;
        }
        return GameOverMenuAction::SaveScore;
    }

    const auto optionCount = canContinue ? 4u : 3u;
    if (input.menuUpPressed != input.menuDownPressed)
    {
        if (input.menuUpPressed)
            selectedOption = selectedOption == 0 ? optionCount - 1 : selectedOption - 1;
        else
            selectedOption = (selectedOption + 1) % optionCount;
    }

    if (!input.menuConfirmPressed)
        return GameOverMenuAction::None;

    if (canContinue && selectedOption == 0)
        return GameOverMenuAction::Continue;

    const auto restartOption = canContinue ? 1u : 0u;
    const auto saveOption = restartOption + 1;
    if (selectedOption == restartOption)
        return GameOverMenuAction::Restart;

    if (selectedOption == saveOption)
    {
        screen = Screen::SaveScore;
        selectedOption = 0;
        saveMessage.clear();
        return GameOverMenuAction::None;
    }

    return GameOverMenuAction::BackToMenu;
}

const std::string& GameOverMenu::GetPlayerName() const
{
    return playerName;
}

void GameOverMenu::SetSaveResult(const bool saved, std::string message)
{
    scoreSaved = saved;
    saveMessage = std::move(message);
    saveSuccessTimeRemaining = saved ? 1.f : 0.f;
}

void GameOverMenu::Reset()
{
    selectedOption = 0;
    screen = Screen::GameOver;
    playerName.clear();
    saveMessage.clear();
    saveSuccessTimeRemaining = 0.f;
    scoreSaved = false;
}

void GameOverMenu::Draw(
    Renderer& renderer,
    const float windowWidth,
    const float windowHeight,
    const int score,
    const unsigned int remainingContinues) const
{
    const bool canContinue = remainingContinues > 0;
    constexpr unsigned int titleSize = 32;
    constexpr unsigned int fieldTextSize = 22;
    const float centerX = windowWidth / 2.f;
    const float contentTop = windowHeight / 2.f - 205.f;
    constexpr float fieldWidth = 390.f;
    constexpr float fieldHeight = 52.f;

    renderer.DrawRectangle(
        {{centerX - 280.f, contentTop - 24.f}, {560.f, 420.f}},
        {239, 226, 198});

    const std::string_view title =
        screen == Screen::GameOver ? "Game Over" : "Save Score";
    const auto [titleWidth, titleHeight] = renderer.MeasureText(title, titleSize);
    renderer.DrawText(
        title,
        {centerX - titleWidth / 2.f, contentTop},
        titleSize,
        {0, 0, 0});

    const auto finalScoreText = "Final Score: " + std::to_string(score);
    const auto [finalScoreWidth, finalScoreHeight] =
        renderer.MeasureText(finalScoreText, 24);
    renderer.DrawText(
        finalScoreText,
        {centerX - finalScoreWidth / 2.f, contentTop + 50.f},
        24,
        {0, 0, 0});

    const auto drawButton = [&renderer](
        const Vector2 position,
        const float width,
        const float height,
        const std::string_view label,
        const bool isSelected,
        const Color color)
    {
        if (isSelected)
        {
            renderer.DrawRectangle(
                {{position.x - 4.f, position.y - 4.f},
                 {width + 8.f, height + 8.f}},
                {255, 215, 95});
        }
        renderer.DrawRectangle({position, {width, height}}, color);
        const auto [labelWidth, labelHeight] = renderer.MeasureText(label, 22);
        renderer.DrawText(
            label,
            {position.x + (width - labelWidth) / 2.f,
             position.y + (height - labelHeight) / 2.f},
            22,
            {255, 255, 255});
    };

    if (screen == Screen::GameOver)
    {
        constexpr float buttonWidth = 270.f;
        constexpr float buttonHeight = 48.f;
        constexpr float buttonGap = 9.f;
        const float buttonX = centerX - buttonWidth / 2.f;
        const float firstButtonY = contentTop + 100.f;
        const auto drawGameOverButton = [&](const unsigned int index,
                                            const std::string_view label,
                                            const Color color)
        {
            drawButton(
                {buttonX,
                 firstButtonY + static_cast<float>(index) * (buttonHeight + buttonGap)},
                buttonWidth,
                buttonHeight,
                label,
                selectedOption == index,
                color);
        };

        if (canContinue)
        {
            const auto continueLabel =
                "Continue [" + std::to_string(remainingContinues) + "]";
            drawGameOverButton(0, continueLabel, {75, 135, 95});
        }
        const auto restartOption = canContinue ? 1u : 0u;
        const auto saveOption = restartOption + 1;
        drawGameOverButton(restartOption, "Restart", {55, 105, 155});
        drawGameOverButton(saveOption, "Save Score", {55, 105, 155});
        const auto backOption = saveOption + 1;
        drawGameOverButton(backOption, "Back to Menu", {145, 95, 85});

        constexpr std::string_view controlsHint = "Up/Down: select | Enter: confirm";
        const auto [hintWidth, hintHeight] = renderer.MeasureText(controlsHint, 15);
        renderer.DrawText(
            controlsHint,
            {centerX - hintWidth / 2.f, contentTop + 355.f},
            15,
            {55, 75, 95});
    }
    else
    {
        constexpr std::string_view nameLabel = "Name (max 20 characters)";
        const auto [nameLabelWidth, nameLabelHeight] =
            renderer.MeasureText(nameLabel, fieldTextSize);
        renderer.DrawText(
            nameLabel,
            {centerX - nameLabelWidth / 2.f, contentTop + 105.f},
            fieldTextSize,
            {25, 45, 70});

        const Vector2 fieldPosition{centerX - fieldWidth / 2.f, contentTop + 135.f};
        if (selectedOption == 0)
        {
            renderer.DrawRectangle(
                {{fieldPosition.x - 4.f, fieldPosition.y - 4.f},
                 {fieldWidth + 8.f, fieldHeight + 8.f}},
                {255, 215, 95});
        }
        renderer.DrawRectangle(
            {fieldPosition, {fieldWidth, fieldHeight}},
            {255, 255, 255});
        renderer.DrawText(
            playerName.empty() ? "Type your name..." : playerName,
            {fieldPosition.x + 12.f, fieldPosition.y + 13.f},
            fieldTextSize,
            {25, 45, 70});

        drawButton(
            {centerX - 150.f, contentTop + 220.f},
            300.f,
            52.f,
            scoreSaved ? "Saved!" : "Save & Exit to Menu",
            selectedOption == 1,
            scoreSaved ? Color{45, 145, 75} : Color{55, 105, 155});

        if (!saveMessage.empty())
        {
            const auto [messageWidth, messageHeight] =
                renderer.MeasureText(saveMessage, 16);
            renderer.DrawText(
                saveMessage,
                {centerX - messageWidth / 2.f, contentTop + 290.f},
                16,
                scoreSaved ? Color{35, 115, 55} : Color{175, 35, 35});
        }

        constexpr std::string_view controlsHint =
            "Type name | Up/Down: select | Enter: confirm | Esc: back";
        const auto [hintWidth, hintHeight] = renderer.MeasureText(controlsHint, 15);
        renderer.DrawText(
            controlsHint,
            {centerX - hintWidth / 2.f, contentTop + 335.f},
            15,
            {55, 75, 95});
    }
}
