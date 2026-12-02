#include "scoring_policies.hpp"

#include <stdexcept>
#include <utility>

namespace tournament
{

std::string_view ClassicScoringPolicy::GetPolicyName() const
{
    return "Классика ФИДЕ (1 / 0.5 / 0)";
}

double ClassicScoringPolicy::WinPoints() const
{
    return 1.0;
}

double ClassicScoringPolicy::DrawPoints() const
{
    return 0.5;
}

double ClassicScoringPolicy::LossPoints() const
{
    return 0.0;
}

std::string_view BilbaoScoringPolicy::GetPolicyName() const
{
    return "Бильбао (3 / 1 / 0)";
}

double BilbaoScoringPolicy::WinPoints() const
{
    return 3.0;
}

double BilbaoScoringPolicy::DrawPoints() const
{
    return 1.0;
}

double BilbaoScoringPolicy::LossPoints() const
{
    return 0.0;
}

std::string_view KnockoutScoringPolicy::GetPolicyName() const
{
    return "На выбывание (2 / 0 / 0)";
}

double KnockoutScoringPolicy::WinPoints() const
{
    return 2.0;
}

double KnockoutScoringPolicy::DrawPoints() const
{
    return 0.0;
}

double KnockoutScoringPolicy::LossPoints() const
{
    return 0.0;
}

TournamentScorer::TournamentScorer(std::string_view tournamentName,
                                   std::unique_ptr<IScoringPolicy> policy)
    : m_tournamentName{ tournamentName.empty() ? "Турнир без названия" : std::string{ tournamentName } }
    , m_policy{ std::move(policy) }
{
    if (!m_policy)
    {
        throw std::invalid_argument{ "Политика подсчёта очков не может быть пустой" };
    }
}

void TournamentScorer::SetPolicy(std::unique_ptr<IScoringPolicy> policy)
{
    if (!policy)
    {
        throw std::invalid_argument{ "Политика подсчёта очков не может быть пустой" };
    }
    m_policy = std::move(policy);
}

std::string_view TournamentScorer::GetTournamentName() const
{
    return m_tournamentName;
}

std::string_view TournamentScorer::GetPolicyName() const
{
    return m_policy->GetPolicyName();
}

double TournamentScorer::CalculatePoints(const Player& player) const
{
    return player.GetWins() * m_policy->WinPoints()
           + player.GetDraws() * m_policy->DrawPoints()
           + player.GetLosses() * m_policy->LossPoints();
}

} // namespace tournament
