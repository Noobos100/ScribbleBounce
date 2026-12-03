module;

module MainMenu;

import BadBunny;
import Bird;
import Door;
import Item;
import Player;

MainMenu::MainMenu(
    const float windowWidth,
    const float windowHeight,
    const IScoreStorage& scoreStorage,
    ControlBindings& bindings,
    std::string controlsMessage)
    : windowWidth(windowWidth),
      windowHeight(windowHeight),
      bindings(&bindings),
      controlsMessage(std::move(controlsMessage))
{
    if (auto result = scoreStorage.LoadScores(); result)
        scores = std::move(*result);
    else
        scoreLoadError = result.error();
}

MainMenuAction MainMenu::Update(const InputState& input)
{
    if (screen == Screen::Scores)
    {
        if (input.menuBackPressed || input.menuConfirmPressed)
        {
            screen = Screen::Main;
            selectedOption = 2;
        }
        return MainMenuAction::None;
    }

    if (screen == Screen::Tutorial)
    {
        if (input.menuBackPressed || input.menuConfirmPressed)
        {
            screen = Screen::Main;
            selectedOption = 1;
        }
        return MainMenuAction::None;
    }

    if (screen == Screen::Controls)
    {
        if (rebindAction)
        {
            if (input.keyPressed)
            {
                if (!bindings->TrySet(*rebindAction, *input.keyPressed))
                {
                    controlsMessage = "That key is already assigned.";
                }
                else if (const auto result = bindings->Save(); !result)
                {
                    controlsMessage = result.error();
                }
                else
                {
                    controlsMessage = "Bindings saved to controls.cfg.";
                }
                rebindAction.reset();
            }
            return MainMenuAction::None;
        }

        if (input.menuBackPressed)
        {
            screen = Screen::Options;
            selectedOption = 0;
            return MainMenuAction::None;
        }

        if (input.menuUpPressed != input.menuDownPressed)
        {
            if (input.menuUpPressed)
                selectedOption = selectedOption == 0
                    ? ControlBindings::Actions.size() - 1
                    : selectedOption - 1;
            else
                selectedOption = (selectedOption + 1) % ControlBindings::Actions.size();
        }

        if (input.menuConfirmPressed)
        {
            rebindAction = ControlBindings::Actions[selectedOption];
            controlsMessage = "Press a key to bind " +
                std::string{bindings->GetActionName(*rebindAction)} + ".";
        }
        return MainMenuAction::None;
    }

    if (input.menuBackPressed)
    {
        if (screen == Screen::Options)
        {
            screen = Screen::Main;
            selectedOption = 3;
        }
        return MainMenuAction::None;
    }

    constexpr std::array<std::string_view, 5> mainOptions{
        "Start", "Tutorial", "Scores", "Options", "Exit"
    };
    constexpr std::array<std::string_view, 2> optionEntries{"Controls", "Back"};
    const auto optionCount = screen == Screen::Main
        ? mainOptions.size()
        : optionEntries.size();

    if (input.menuUpPressed != input.menuDownPressed)
    {
        if (input.menuUpPressed)
            selectedOption = selectedOption == 0 ? optionCount - 1 : selectedOption - 1;
        else
            selectedOption = (selectedOption + 1) % optionCount;
    }

    if (!input.menuConfirmPressed)
        return MainMenuAction::None;

    if (screen == Screen::Options)
    {
        if (selectedOption == 0)
        {
            screen = Screen::Controls;
            selectedOption = 0;
        }
        else
        {
            screen = Screen::Main;
            selectedOption = 3;
        }
        return MainMenuAction::None;
    }

    switch (selectedOption)
    {
    case 0:
        return MainMenuAction::Start;
    case 1:
        screen = Screen::Tutorial;
        selectedOption = 0;
        return MainMenuAction::None;
    case 2:
        screen = Screen::Scores;
        selectedOption = 0;
        return MainMenuAction::None;
    case 3:
        screen = Screen::Options;
        selectedOption = 0;
        return MainMenuAction::None;
    case 4:
        return MainMenuAction::Exit;
    default:
        return MainMenuAction::None;
    }
}

void MainMenu::Draw(Renderer& renderer) const
{
    const std::string_view title = screen == Screen::Main
        ? "ScribbleBounce"
        : screen == Screen::Tutorial
            ? "Tutorial"
            : screen == Screen::Scores
                ? "Scores"
                : screen == Screen::Options ? "Options" : "Controls";
    const unsigned int titleSize = screen == Screen::Main ? 64 : 48;
    const auto [titleWidth, titleHeight] = renderer.MeasureText(title, titleSize);
    renderer.DrawText(
        title,
        {(windowWidth - titleWidth) / 2.f,
         screen == Screen::Main ? windowHeight * 0.1f : screen == Screen::Tutorial ? 48.f : 65.f},
        titleSize,
        {25, 45, 70});

    if (screen == Screen::Tutorial)
    {
        constexpr Color textColor{25, 45, 70};
        constexpr unsigned int sectionTextSize = 25;

        constexpr std::string_view playerLabel = "This is you.";
        const auto playerLabelSize = renderer.MeasureText(playerLabel, 24);
        constexpr float playerSpriteWidth = 40.f;
        constexpr float playerLabelGap = 12.f;
        const float groupWidth = playerSpriteWidth + playerLabelGap + playerLabelSize.width;
        const float groupLeft = (windowWidth - groupWidth) / 2.f;

        Player player(groupLeft * 2.f + playerSpriteWidth, 170.f);
        player.Draw(renderer);
        renderer.DrawText(
            playerLabel,
            {groupLeft + playerSpriteWidth + playerLabelGap, 131.f},
            24,
            textColor);

        constexpr std::string_view goalText = "You must get to the top";
        const auto [goalWidth, goalHeight] = renderer.MeasureText(goalText, sectionTextSize);
        renderer.DrawText(
            goalText,
            {(windowWidth - goalWidth) / 2.f, 185.f},
            sectionTextSize,
            textColor);

        constexpr std::string_view avoidTitle = "Things you have to avoid:";
        const auto [avoidWidth, avoidHeight] = renderer.MeasureText(avoidTitle, sectionTextSize);
        renderer.DrawText(
            avoidTitle,
            {(windowWidth - avoidWidth) / 2.f, 235.f},
            sectionTextSize,
            textColor);

        Bird bird({285.f, 285.f}, {285.f, 285.f});
        bird.Draw(renderer);
        renderer.DrawText("birds", {330.f, 287.f}, 22, textColor);

        BadBunny bunny({{440.f, 307.f}, {50.f, 4.f}});
        bunny.Draw(renderer);
        renderer.DrawText("bad bunnies", {484.f, 287.f}, 22, textColor);

        constexpr std::string_view coolThingsTitle = "Cool things:";
        const auto [coolThingsWidth, coolThingsHeight] =
            renderer.MeasureText(coolThingsTitle, sectionTextSize);
        renderer.DrawText(
            coolThingsTitle,
            {(windowWidth - coolThingsWidth) / 2.f, 355.f},
            sectionTextSize,
            textColor);
        renderer.DrawText("bonuses", {125.f, 420.f}, 22, textColor);

        constexpr std::array bonusTypes{
            ItemType::Heart,
            ItemType::PurpleShoes,
            ItemType::Anvil,
            ItemType::YellowStar
        };
        constexpr std::array bonusPositions{
            Vector2{240.f, 420.f},
            Vector2{285.f, 420.f},
            Vector2{330.f, 420.f},
            Vector2{375.f, 420.f}
        };
        for (std::size_t index = 0; index < bonusTypes.size(); ++index)
        {
            Item bonus(bonusTypes[index], bonusPositions[index]);
            bonus.Draw(renderer);
        }

        renderer.DrawText("???:", {525.f, 420.f}, 22, textColor);
        Door door({655.f, 434.f}, 14.f);
        door.Draw(renderer);

        constexpr std::string_view backHint = "Press Enter or Escape to go back";
        const auto [hintWidth, hintHeight] = renderer.MeasureText(backHint, 18);
        renderer.DrawText(
            backHint,
            {(windowWidth - hintWidth) / 2.f, windowHeight - hintHeight - 24.f},
            18,
            {55, 75, 95});
        return;
    }

    if (screen == Screen::Controls)
    {
        constexpr std::array<std::pair<ControlAction, std::string_view>, 9> controls{{
            {ControlAction::MoveLeft, "Move left"},
            {ControlAction::MoveRight, "Move right"},
            {ControlAction::UseAnvil, "Use anvil (hold)"},
            {ControlAction::Pause, "Pause / resume"},
            {ControlAction::MenuUp, "Navigate up"},
            {ControlAction::MenuDown, "Navigate down"},
            {ControlAction::Confirm, "Select / confirm"},
            {ControlAction::Back, "Go back"},
            {ControlAction::Backspace, "Delete name character"}
        }};
        constexpr float markerX = 88.f;
        constexpr float keyColumnX = 120.f;
        constexpr float actionColumnX = 330.f;
        constexpr float firstRowY = 135.f;
        constexpr float rowSpacing = 36.f;
        constexpr unsigned int textSize = 20;

        for (std::size_t index = 0; index < controls.size(); ++index)
        {
            const float rowY = firstRowY + index * rowSpacing;
            const auto [action, label] = controls[index];
            const bool isSelected = index == selectedOption;
            const Color textColor = isSelected ? Color{20, 85, 145} : Color{25, 45, 70};
            if (isSelected)
                renderer.DrawText(">", {markerX, rowY}, textSize, textColor);

            const std::string bindingText = rebindAction == action
                ? "Press a key..."
                : std::string{bindings->GetKeyName(bindings->Get(action))};
            renderer.DrawText(bindingText, {keyColumnX, rowY}, textSize, textColor);
            renderer.DrawText(label, {actionColumnX, rowY}, textSize, textColor);
        }

        if (!controlsMessage.empty())
            renderer.DrawText(controlsMessage, {keyColumnX, 475.f}, 17, {145, 55, 35});

        const std::string backHint =
            "Press " + std::string{bindings->GetKeyName(bindings->Get(ControlAction::Confirm))} +
            " to rebind; " +
            std::string{bindings->GetKeyName(bindings->Get(ControlAction::Back))} +
            " to return";
        const auto [hintWidth, hintHeight] = renderer.MeasureText(backHint, 18);
        renderer.DrawText(
            backHint,
            {(windowWidth - hintWidth) / 2.f, windowHeight - hintHeight - 28.f},
            18,
            {55, 75, 95});
        return;
    }

    if (screen == Screen::Scores)
    {
        constexpr unsigned int scoresTextSize = 18;
        constexpr float scoresTop = 125.f;
        constexpr float scoresRowSpacing = 21.f;

        if (!scoreLoadError.empty())
        {
            const auto [errorWidth, errorHeight] =
                renderer.MeasureText(scoreLoadError, scoresTextSize);
            renderer.DrawText(
                scoreLoadError,
                {(windowWidth - errorWidth) / 2.f, scoresTop},
                scoresTextSize,
                {175, 35, 35});
        }
        else if (scores.empty())
        {
            constexpr std::string_view emptyText = "No scores yet";
            const auto [emptyWidth, emptyHeight] =
                renderer.MeasureText(emptyText, scoresTextSize);
            renderer.DrawText(
                emptyText,
                {(windowWidth - emptyWidth) / 2.f, scoresTop},
                scoresTextSize,
                {55, 75, 95});
        }
        else
        {
            for (std::size_t index = 0; index < scores.size(); ++index)
            {
                const std::string scoreText =
                    std::to_string(index + 1) + ". " +
                    scores[index].first + "  " +
                    std::to_string(scores[index].second);
                const auto [scoreWidth, scoreHeight] =
                    renderer.MeasureText(scoreText, scoresTextSize);
                renderer.DrawText(
                    scoreText,
                    {(windowWidth - scoreWidth) / 2.f,
                     scoresTop + scoresRowSpacing * static_cast<float>(index + 1)},
                    scoresTextSize,
                    {25, 45, 70});
            }
        }

        constexpr std::string_view backHint = "Press Enter or Escape to go back";
        const auto [hintWidth, hintHeight] =
            renderer.MeasureText(backHint, 18);
        renderer.DrawText(
            backHint,
            {(windowWidth - hintWidth) / 2.f,
             windowHeight - hintHeight - 20.f},
            18,
            {55, 75, 95});
        return;
    }

    constexpr std::array<std::string_view, 5> mainOptions{
        "Start", "Tutorial", "Scores", "Options", "Exit"
    };
    constexpr std::array<std::string_view, 2> optionEntries{"Controls", "Back"};
    const std::span<const std::string_view> menuOptions = screen == Screen::Main
        ? std::span<const std::string_view>{mainOptions}
        : std::span<const std::string_view>{optionEntries};
    constexpr float buttonWidth = 240.f;
    constexpr float buttonHeight = 64.f;
    constexpr float buttonGap = 24.f;
    const float menuHeight =
        buttonHeight * static_cast<float>(menuOptions.size()) +
        buttonGap * static_cast<float>(menuOptions.size() - 1);
    const float firstButtonY = (windowHeight - menuHeight) / 2.f + 50.f;

    for (std::size_t index = 0; index < menuOptions.size(); ++index)
    {
        const float buttonY = firstButtonY + static_cast<float>(index) * (buttonHeight + buttonGap);
        const bool isSelected = index == selectedOption;
        const Color buttonColor = isSelected
            ? Color{55, 105, 155}
            : Color{75, 95, 115};
        const Vector2 buttonPosition{(windowWidth - buttonWidth) / 2.f, buttonY};

        if (isSelected)
        {
            renderer.DrawRectangle(
                {{buttonPosition.x - 4.f, buttonPosition.y - 4.f},
                 {buttonWidth + 8.f, buttonHeight + 8.f}},
                {255, 215, 95});
        }
        renderer.DrawRectangle(
            {buttonPosition, {buttonWidth, buttonHeight}},
            buttonColor);

        const auto [labelWidth, labelHeight] =
            renderer.MeasureText(menuOptions[index], 30);
        renderer.DrawText(
            menuOptions[index],
            {(windowWidth - labelWidth) / 2.f,
             buttonY + (buttonHeight - labelHeight) / 2.f},
            30,
            {255, 255, 255});
    }
}
