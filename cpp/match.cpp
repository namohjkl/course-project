//
// ФАЙЛ match.cpp
//
#include "match.hpp"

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
        std::cout << "[error] Match created without one of the players\n";
    }
    else if (first == second)
    {
        std::cout << "[error] A player can't play against himself\n";
    }
    std::cout << "[ctor] Match created: " << NameOf(m_first) << " vs " << NameOf(m_second) << "\n";
}

Match::~Match()
{
    std::cout << "[dtor] Match destroyed: " << NameOf(m_first) << " vs " << NameOf(m_second) << "\n";
}

bool Match::Start()
{
    if (m_state != State::ePlanned)
    {
        std::cout << "[rule] Can't start: match is " << ToString(m_state) << ", not Planned\n";
        return false;
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        std::cout << "[rule] Can't start: one of the players no longer exists (withdrawn)\n";
        return false;
    }
    if (first == second)
    {
        std::cout << "[rule] Can't start: the match needs two different players\n";
        return false;
    }

    m_state = State::eInProgress;
    std::cout << "Match started: " << first->GetName() << " vs " << second->GetName() << "\n";
    return true;
}

bool Match::Finish(Result::Outcome outcome)
{
    // правило: результат фиксируется только для идущего матча
    if (m_state != State::eInProgress)
    {
        std::cout << "[rule] Can't finish: match is " << ToString(m_state) << ", not InProgress\n";
        return false;
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        std::cout << "[rule] Can't finish: one of the players no longer exists\n";
        return false;
    }

    if (!m_result.Record(outcome))
    {
        return false;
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
    return true;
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
