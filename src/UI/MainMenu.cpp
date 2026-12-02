module;

module MainMenu;

MainMenu::MainMenu(const float windowWidth, const float windowHeight)
    : windowWidth(windowWidth),
      windowHeight(windowHeight)
{
}

MainMenuAction MainMenu::Update(const InputState input)
{
    if (screen == Screen::Controls)
    {
        if (input.menuBackPressed || input.menuConfirmPressed)
        {
            screen = Screen::Options;
            selectedOption = 0;
        }
        return MainMenuAction::None;
    }

    if (input.menuBackPressed)
    {
        if (screen == Screen::Options)
        {
            screen = Screen::Main;
            selectedOption = 0;
        }
        return MainMenuAction::None;
    }

    constexpr std::array<std::string_view, 3> mainOptions{"Start", "Options", "Exit"};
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
            selectedOption = 1;
        }
        return MainMenuAction::None;
    }

    switch (selectedOption)
    {
    case 0:
        return MainMenuAction::Start;
    case 1:
        screen = Screen::Options;
        selectedOption = 0;
        return MainMenuAction::None;
    case 2:
        return MainMenuAction::Exit;
    default:
        return MainMenuAction::None;
    }
}

void MainMenu::Draw(Renderer& renderer) const
{
    const std::string_view title = screen == Screen::Main
        ? "ScribbleBounce"
        : screen == Screen::Options ? "Options" : "Controls";
    const unsigned int titleSize = screen == Screen::Main ? 64 : 48;
    const auto [titleWidth, titleHeight] = renderer.MeasureText(title, titleSize);
    renderer.DrawText(
        title,
        {(windowWidth - titleWidth) / 2.f, screen == Screen::Main ? windowHeight * 0.22f : 65.f},
        titleSize,
        {25, 45, 70});

    if (screen == Screen::Controls)
    {
        constexpr std::array<std::pair<std::string_view, std::string_view>, 7> controls{{
            {"Left / Right", "Move horizontally"},
            {"Space (hold)", "Use anvil while active"},
            {"P", "Pause / resume"},
            {"R", "Restart after game over"},
            {"C", "Continue after game over (if available)"},
            {"Up / Down", "Navigate menu options"},
            {"Enter / Escape", "Select / go back"}
        }};
        constexpr float keyColumnX = 120.f;
        constexpr float actionColumnX = 350.f;
        constexpr float firstRowY = 165.f;
        constexpr float rowSpacing = 42.f;
        constexpr unsigned int textSize = 22;

        for (std::size_t index = 0; index < controls.size(); ++index)
        {
            const float rowY = firstRowY + index * rowSpacing;
            renderer.DrawText(controls[index].first, {keyColumnX, rowY}, textSize, {25, 45, 70});
            renderer.DrawText(controls[index].second, {actionColumnX, rowY}, textSize, {25, 45, 70});
        }

        constexpr std::string_view backHint = "Press Enter or Escape to go back";
        const auto [hintWidth, hintHeight] = renderer.MeasureText(backHint, 18);
        renderer.DrawText(
            backHint,
            {(windowWidth - hintWidth) / 2.f, windowHeight - hintHeight - 28.f},
            18,
            {55, 75, 95});
        return;
    }

    constexpr std::array<std::string_view, 3> mainOptions{"Start", "Options", "Exit"};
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
