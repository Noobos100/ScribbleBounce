module;
#include <fstream>

module ControlBindings;

namespace
{
constexpr std::array<std::string_view, ControlBindings::Actions.size()> actionNames{
    "move_left",
    "move_right",
    "use_anvil",
    "pause",
    "menu_up",
    "menu_down",
    "confirm",
    "back",
    "backspace"
};

constexpr std::array<std::string_view, 46> keyNames{
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
    "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "Space", "Enter",
    "Escape", "Backspace", "Tab", "Left", "Right", "Up", "Down"
};

std::optional<ControlAction> ParseAction(const std::string_view name)
{
    for (std::size_t index = 0; index < actionNames.size(); ++index)
    {
        if (actionNames[index] == name)
            return ControlBindings::Actions[index];
    }
    return std::nullopt;
}

KeyboardKey MakeKeyboardKey(const int index)
{
    return static_cast<KeyboardKey>(
        index < 26 ? 'A' + index :
        index < 36 ? '0' + index - 26 :
        256 + index - 36);
}

std::optional<KeyboardKey> ParseKey(const std::string_view name)
{
    for (const auto key : std::views::iota(0, static_cast<int>(keyNames.size())))
    {
        const auto index = static_cast<std::size_t>(key);
        if (keyNames[index] == name)
            return MakeKeyboardKey(key);
    }
    return std::nullopt;
}
}

KeyboardKey ControlBindings::Get(const ControlAction action) const
{
    return keys[static_cast<std::size_t>(action)];
}

bool ControlBindings::TrySet(const ControlAction action, const KeyboardKey key)
{
    for (const auto otherAction : Actions)
    {
        if (otherAction != action && Get(otherAction) == key)
            return false;
    }

    keys[static_cast<std::size_t>(action)] = key;
    return true;
}

std::string_view ControlBindings::GetActionName(const ControlAction action) const
{
    return actionNames[static_cast<std::size_t>(action)];
}

std::string_view ControlBindings::GetKeyName(const KeyboardKey key) const
{
    for (const auto index : std::views::iota(0, static_cast<int>(keyNames.size())))
    {
        if (MakeKeyboardKey(index) == key)
            return keyNames[static_cast<std::size_t>(index)];
    }
    return "Unknown";
}

std::expected<void, std::string> ControlBindings::Load()
{
    std::ifstream file{"controls.cfg"};
    if (!file)
    {
        std::error_code statusError;
        if (!std::filesystem::exists("controls.cfg", statusError) && !statusError)
            return {};
        return std::unexpected{"Unable to open controls.cfg for reading."};
    }

    std::string warning;
    std::string line;
    std::size_t lineNumber{};
    while (std::getline(file, line))
    {
        ++lineNumber;
        if (line.empty() || line.front() == '#')
            continue;

        const auto separator = line.find('=');
        if (separator == std::string::npos)
        {
            if (warning.empty())
                warning = "Invalid controls.cfg entry on line " + std::to_string(lineNumber) + ".";
            continue;
        }

        const auto action = ParseAction(std::string_view{line}.substr(0, separator));
        const auto key = ParseKey(std::string_view{line}.substr(separator + 1));
        if (!action || !key)
        {
            if (warning.empty())
                warning = "Invalid control or key on line " + std::to_string(lineNumber) + ".";
            continue;
        }

        if (!TrySet(*action, *key))
        {
            if (warning.empty())
                warning = "Duplicate key in controls.cfg on line " + std::to_string(lineNumber) + ".";
            continue;
        }
    }

    if (file.bad())
        return std::unexpected{"Failed while reading controls.cfg."};
    if (!warning.empty())
        return std::unexpected{std::move(warning)};
    return {};
}

std::expected<void, std::string> ControlBindings::Save() const
{
    std::ofstream file{"controls.cfg", std::ios::out | std::ios::trunc};
    if (!file)
        return std::unexpected{"Unable to open controls.cfg for writing."};

    for (const auto action : Actions)
        file << GetActionName(action) << '=' << GetKeyName(Get(action)) << '\n';
    file.flush();
    if (!file)
        return std::unexpected{"Failed while writing controls.cfg."};
    return {};
}
