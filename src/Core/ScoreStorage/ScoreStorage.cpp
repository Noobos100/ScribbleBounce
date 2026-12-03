module ScoreStorage;

namespace
{
std::vector<std::string> ParseCsvLine(const std::string& line)
{
    std::vector<std::string> fields;
    std::string field;
    bool quoted = false;

    for (std::size_t index = 0; index < line.size(); ++index)
    {
        const char character = line[index];
        if (character == '"')
        {
            if (quoted && index + 1 < line.size() && line[index + 1] == '"')
            {
                field.push_back('"');
                ++index;
            }
            else
            {
                quoted = !quoted;
            }
        }
        else if (character == ',' && !quoted)
        {
            fields.push_back(field);
            field.clear();
        }
        else
        {
            field.push_back(character);
        }
    }

    fields.push_back(field);
    return fields;
}
}

std::expected<std::vector<std::pair<std::string, int>>, std::string>
ScoreStorage::LoadScores() const
{
    std::vector<std::pair<std::string, int>> loadedScores;
    const std::filesystem::path filePath{"scores.csv"};
    std::error_code fileStatusError;
    if (!std::filesystem::exists(filePath, fileStatusError))
    {
        if (fileStatusError)
            return std::unexpected{"Unable to check scores.csv: " + fileStatusError.message()};
        return loadedScores;
    }

    std::ifstream file(filePath);
    if (!file)
        return std::unexpected{"Unable to open scores.csv for reading."};

    std::string line;
    bool headerSkipped = false;
    while (std::getline(file, line))
    {
        if (!headerSkipped)
        {
            headerSkipped = true;
            if (line == "name,score")
                continue;
        }

        const auto fields = ParseCsvLine(line);
        if (fields.size() < 2)
            continue;

        try
        {
            loadedScores.emplace_back(fields[0], std::stoi(fields[1]));
        }
        catch (...)
        {
            continue;
        }
    }

    if (file.bad())
        return std::unexpected{"Failed while reading scores.csv."};

    std::ranges::sort(
        loadedScores,
        [](const auto& first, const auto& second)
        {
            return first.second > second.second;
        });
    if (loadedScores.size() > 20)
        loadedScores.resize(20);

    return loadedScores;
}

std::expected<void, std::string> ScoreStorage::AppendScore(
    const std::string_view name,
    const int score)
{
    std::ofstream file("scores.csv", std::ios::out | std::ios::app);
    if (!file)
        return std::unexpected{"Unable to open scores.csv for writing."};

    file.seekp(0, std::ios::end);
    if (!file)
        return std::unexpected{"Unable to seek to the end of scores.csv."};

    if (file.tellp() == std::streampos{0})
        file << "name,score\n";

    const bool quoteName = name.find_first_of(",\"\r\n") != std::string_view::npos;
    if (quoteName)
        file.put('"');

    for (const char character : name)
    {
        if (character == '"')
            file.put('"');
        file.put(character);
    }

    if (quoteName)
        file.put('"');
    file << ',' << score << '\n';

    if (!file)
        return std::unexpected{"Failed while writing to scores.csv."};

    return {};
}
