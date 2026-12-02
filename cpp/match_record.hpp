#pragma once

#include "tournament_points.hpp"

#include <algorithm>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace tournament
{

struct MatchRecord
{
    std::string player{};
    std::string gameTitle{};
    int wins{ 0 };
    int draws{ 0 };
    int durationMinutes{ 0 };
    bool disqualified{ false };
};

// Демонстрация захвата [this] в лямбде внутри метода класса.
class TournamentJournal
{
private:
    int m_longGameThreshold{ 25 };
    std::vector<MatchRecord> m_records{};

public:
    TournamentJournal(int longGameThreshold, std::vector<MatchRecord> records)
        : m_longGameThreshold{ longGameThreshold }
        , m_records{ std::move(records) }
    {}

    [[nodiscard]] int GetThreshold() const
    {
        return m_longGameThreshold;
    }

    [[nodiscard]] std::ptrdiff_t CountLongGames() const
    {
        return std::ranges::count_if(m_records, [this](const MatchRecord& rec) {
            return !rec.disqualified && rec.durationMinutes >= m_longGameThreshold;
        });
    }
};

// Хранение поведения в поле std::function и смена поведения лямбдой.
class LambdaScorer
{
public:
    using Formula = std::function<TournamentPoints(const MatchRecord&)>;

private:
    Formula m_formula{};

public:
    explicit LambdaScorer(Formula formula)
        : m_formula{ std::move(formula) }
    {
        if (!m_formula)
        {
            throw std::invalid_argument{ "формула LambdaScorer не может быть пустой" };
        }
    }

    void SetFormula(Formula formula)
    {
        if (!formula)
        {
            throw std::invalid_argument{ "формула LambdaScorer не может быть пустой" };
        }
        m_formula = std::move(formula);
    }

    [[nodiscard]] TournamentPoints Evaluate(const MatchRecord& record) const
    {
        return m_formula(record);
    }
};

// Варианты исхода партии для std::variant + std::visit.
struct NormalWin
{
    std::string winner{};
    int moves{ 0 };
    TournamentPoints award{ 1, 0 };
};

struct AgreedDraw
{
    int moves{ 0 };
    TournamentPoints award{ 0, 1 };
};

struct TechnicalForfeit
{
    std::string absentPlayer{};
    std::string reason{};
};

using MatchResolution = std::variant<NormalWin, AgreedDraw, TechnicalForfeit>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

} // namespace tournament
