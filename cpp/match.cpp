//
// ФАЙЛ match.cpp
//
#include "match.hpp"
#include "tournament_exceptions.hpp"

#include <iostream>
#include <string>

namespace tournament
{

namespace
{

std::string NameOf(const std::weak_ptr<Player>& player)
{
    if (const auto locked = player.lock())
    {
        return std::string(locked->GetName());
    }
    return "<withdrawn>";
}

} // namespace

Match::Match(const std::shared_ptr<Player>& first, const std::shared_ptr<Player>& second)
    : m_first{ first }
    , m_second{ second }
{
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "match requires two registered players (null pointer)" };
    }
    if (first == second)
    {
        throw InvalidParticipantError{ "player '" + std::string{ first->GetName() }
                                       + "' cannot play against himself" };
    }
    std::cout << "[ctor] Match created: " << NameOf(m_first) << " vs " << NameOf(m_second) << "\n";
}

Match::~Match() noexcept
{
    std::cout << "[dtor] Match destroyed: " << NameOf(m_first) << " vs " << NameOf(m_second) << "\n";
}

void Match::Start()
{
    // Строгая гарантия: все проверки выполняются до изменения состояния m_state.
    if (m_state != State::ePlanned)
    {
        throw MatchStateError{ "cannot start match in state " + std::string{ ToString(m_state) } };
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "cannot start match: one of the players withdrew" };
    }

    m_state = State::eInProgress;
    std::cout << "Match started: " << first->GetName() << " vs " << second->GetName() << "\n";
}

void Match::Finish(Result::Outcome outcome)
{
    // Строгая гарантия: все проверки выполняются до изменения m_result, m_state и статистики.
    if (m_state != State::eInProgress)
    {
        throw MatchStateError{ "cannot finish match in state " + std::string{ ToString(m_state) }
                               + " (must be InProgress)" };
    }
    if (outcome == Result::Outcome::eNone)
    {
        throw MatchStateError{ "cannot finish match with empty outcome (None)" };
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "cannot finish match: one of the players withdrew" };
    }

    if (!m_result.Record(outcome))
    {
        throw MatchStateError{ "match result is already recorded and immutable" };
    }
    m_state = State::eFinished;

    switch (outcome)
    {
        case Result::Outcome::eFirstWin:
            first->AddWin();
            second->AddLoss();
            break;
        case Result::Outcome::eSecondWin:
            first->AddLoss();
            second->AddWin();
            break;
        case Result::Outcome::eDraw:
            first->AddDraw();
            second->AddDraw();
            break;
        case Result::Outcome::eNone:
            break;
    }

    std::cout << "Match finished: " << Result::ToString(outcome) << "\n";
}

void Match::PrintState() const
{
    std::cout << "Match{" << NameOf(m_first) << " vs " << NameOf(m_second) << "} state=" << ToString(m_state)
              << " result=" << Result::ToString(m_result.Get()) << "\n";
}

const char* Match::ToString(State state)
{
    switch (state)
    {
        case State::ePlanned:    return "Planned";
        case State::eInProgress: return "InProgress";
        case State::eFinished:   return "Finished";
    }
    return "Unknown";
}

} // namespace tournament
