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
    return "<выбыл>";
}

} // namespace

Match::Match(const std::shared_ptr<Player>& first, const std::shared_ptr<Player>& second)
    : m_first{ first }
    , m_second{ second }
{
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "для матча нужны два зарегистрированных игрока (nullptr)" };
    }
    if (first == second)
    {
        throw InvalidParticipantError{ "игрок «" + std::string{ first->GetName() }
                                       + "» не может играть против самого себя" };
    }
    std::cout << "[конструктор] Создан матч: " << NameOf(m_first) << " против " << NameOf(m_second) << "\n";
}

Match::~Match() noexcept
{
    std::cout << "[деструктор] Уничтожен матч: " << NameOf(m_first) << " против " << NameOf(m_second) << "\n";
}

void Match::Start()
{
    if (m_state != State::ePlanned)
    {
        throw MatchStateError{ "нельзя начать матч в состоянии «" + std::string{ ToString(m_state) } + "»" };
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "нельзя начать матч: один из игроков выбыл из турнира" };
    }

    m_state = State::eInProgress;
    std::cout << "Матч начат: " << first->GetName() << " против " << second->GetName() << "\n";
}

void Match::Finish(Result::Outcome outcome)
{
    if (m_state != State::eInProgress)
    {
        throw MatchStateError{ "нельзя завершить матч в состоянии «" + std::string{ ToString(m_state) }
                               + "» (ожидается «идёт»)" };
    }
    if (outcome == Result::Outcome::eNone)
    {
        throw MatchStateError{ "нельзя завершить матч с пустым исходом" };
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        throw InvalidParticipantError{ "нельзя завершить матч: один из игроков выбыл" };
    }

    if (!m_result.Record(outcome))
    {
        throw MatchStateError{ "результат матча уже зафиксирован и неизменяем" };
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

    std::cout << "Матч завершён: " << Result::ToString(outcome) << "\n";
}

void Match::PrintState() const
{
    std::cout << "Матч{" << NameOf(m_first) << " против " << NameOf(m_second)
              << "} состояние=" << ToString(m_state)
              << ", результат=" << Result::ToString(m_result.Get()) << "\n";
}

const char* Match::ToString(State state)
{
    switch (state)
    {
        case State::ePlanned:    return "запланирован";
        case State::eInProgress: return "идёт";
        case State::eFinished:   return "завершён";
    }
    return "неизвестно";
}

} // namespace tournament
