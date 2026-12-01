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
    return "<выбыл>";
}

} // namespace

Match::Match(const std::shared_ptr<Player>& first, const std::shared_ptr<Player>& second)
    : m_first{ first }
    , m_second{ second }
{
    if (first == nullptr || second == nullptr)
    {
        std::cout << "[ошибка] Матч создан без одного из игроков\n";
    }
    else if (first == second)
    {
        std::cout << "[ошибка] Игрок не может играть против самого себя\n";
    }
    std::cout << "[конструктор] Создан матч: " << NameOf(m_first) << " против " << NameOf(m_second) << "\n";
}

Match::~Match()
{
    std::cout << "[деструктор] Уничтожен матч: " << NameOf(m_first) << " против " << NameOf(m_second) << "\n";
}

bool Match::Start()
{
    if (m_state != State::ePlanned)
    {
        std::cout << "[правило] Нельзя начать матч: состояние «" << ToString(m_state)
                  << "», ожидается «запланирован»\n";
        return false;
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        std::cout << "[правило] Нельзя начать матч: один из игроков уже выбыл из турнира\n";
        return false;
    }
    if (first == second)
    {
        std::cout << "[правило] Нельзя начать матч: нужны два разных игрока\n";
        return false;
    }

    m_state = State::eInProgress;
    std::cout << "Матч начат: " << first->GetName() << " против " << second->GetName() << "\n";
    return true;
}

bool Match::Finish(Result::Outcome outcome)
{
    // правило: результат фиксируется только для идущего матча
    if (m_state != State::eInProgress)
    {
        std::cout << "[правило] Нельзя завершить матч: состояние «" << ToString(m_state)
                  << "», ожидается «идёт»\n";
        return false;
    }

    const auto first  = m_first.lock();
    const auto second = m_second.lock();
    if (first == nullptr || second == nullptr)
    {
        std::cout << "[правило] Нельзя завершить матч: один из игроков уже выбыл\n";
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

    std::cout << "Матч завершён: " << Result::ToString(outcome) << "\n";
    return true;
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
