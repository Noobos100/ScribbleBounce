export module ScoreStorage;

import std;
import IScoreStorage;

/// Stores score records in the local CSV score file.
export class ScoreStorage : public IScoreStorage
{
public:
    /// Loads up to 20 scores from scores.csv, highest score first.
    std::expected<std::vector<std::pair<std::string, int>>, std::string>
    LoadScores() const override;

    /// Appends a CSV-escaped name and score to scores.csv in the working directory.
    std::expected<void, std::string> AppendScore(
        std::string_view name,
        int score) override;
};
