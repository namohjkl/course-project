#pragma once

#include "i_scoring_policy.hpp"
#include "player.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Классическая система ФИДЕ: 1 / 0.5 / 0
class ClassicScoringPolicy final : public IScoringPolicy
{
public:
    [[nodiscard]] std::string_view GetPolicyName() const override;
    [[nodiscard]] double WinPoints() const override;
    [[nodiscard]] double DrawPoints() const override;
    [[nodiscard]] double LossPoints() const override;
};

// Система Бильбао (футбольная): 3 / 1 / 0
class BilbaoScoringPolicy final : public IScoringPolicy
{
public:
    [[nodiscard]] std::string_view GetPolicyName() const override;
    [[nodiscard]] double WinPoints() const override;
    [[nodiscard]] double DrawPoints() const override;
    [[nodiscard]] double LossPoints() const override;
};

// Олимпийская система (на выбывание): 2 / 0 / 0
class KnockoutScoringPolicy final : public IScoringPolicy
{
public:
    [[nodiscard]] std::string_view GetPolicyName() const override;
    [[nodiscard]] double WinPoints() const override;
    [[nodiscard]] double DrawPoints() const override;
    [[nodiscard]] double LossPoints() const override;
};

// Конфигурируемый объект: делегирует расчёт очков объекту поведения IScoringPolicy.
class TournamentScorer
{
private:
    std::string m_tournamentName{};
    std::unique_ptr<IScoringPolicy> m_policy{};

public:
    TournamentScorer(std::string_view tournamentName, std::unique_ptr<IScoringPolicy> policy);

    TournamentScorer(const TournamentScorer&)            = delete;
    TournamentScorer& operator=(const TournamentScorer&) = delete;
    TournamentScorer(TournamentScorer&&) noexcept            = default;
    TournamentScorer& operator=(TournamentScorer&&) noexcept = default;
    ~TournamentScorer() noexcept                             = default;

    // Динамическое конфигурирование: смена правила начисления очков во время работы.
    void SetPolicy(std::unique_ptr<IScoringPolicy> policy);

    [[nodiscard]] std::string_view GetTournamentName() const;
    [[nodiscard]] std::string_view GetPolicyName() const;
    [[nodiscard]] double CalculatePoints(const Player& player) const;
};

} // namespace tournament
