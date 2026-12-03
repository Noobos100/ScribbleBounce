export module IScoreStorage;

import std;

/// Provides score persistence independently of its storage backend.
export class IScoreStorage
{
public:
    virtual ~IScoreStorage() = default;

    /// Loads scores ordered from highest to lowest.
    virtual std::expected<std::vector<std::pair<std::string, int>>, std::string>
    LoadScores() const = 0;

    /// Appends a score record.
    virtual std::expected<void, std::string> AppendScore(
        std::string_view name,
        int score) = 0;
};
