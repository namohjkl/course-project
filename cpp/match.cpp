#include "match.hpp"

#include <iostream>

namespace
{

const char* ToString(Match::State state)
{
    switch (state)
    {
        case Match::State::ePlanned:    return "Запланирован";
        case Match::State::eInProgress: return "Идёт";
        case Match::State::eFinished:   return "Завершён";
    }
    return "Неизвестно";
}

} // namespace

Match::Match(Player* p1, Player* p2)
    : m_p1{ p1 }
    , m_p2{ p2 }
{
    if (m_p1 == nullptr || m_p2 == nullptr)
    {
        std::cout << "[ошибка] Матч создан с пустым указателем на игрока\n";
    }
}

Match::~Match()
{
    std::cout << "[деструктор] Match уничтожен\n";
}

bool Match::Start()
{
    if (m_state != State::ePlanned)
    {
        std::cout << "[правило] Нельзя начать: матч не в состоянии «Запланирован»\n";
        return false;
    }
    if (m_p1 == nullptr || m_p2 == nullptr)
    {
        std::cout << "[правило] Нельзя начать: игроки не заданы\n";
        return false;
    }

    m_state = State::eInProgress;
    std::cout << "Матч начат: " << m_p1->GetName() << " против " << m_p2->GetName() << "\n";
    return true;
}

bool Match::Finish(Result::Outcome outcome)
{
    // правило: результат можно зафиксировать только для идущего матча
    if (m_state != State::eInProgress)
    {
        std::cout << "[правило] Нельзя завершить: матч не в состоянии «Идёт»\n";
        return false;
    }

    m_result.Set(outcome);
    m_state = State::eFinished;

    if (outcome == Result::Outcome::eFirstWin)
    {
        m_p1->AddWin();
        m_p2->AddLoss();
    }
    else if (outcome == Result::Outcome::eSecondWin)
    {
        m_p1->AddLoss();
        m_p2->AddWin();
    }
    else if (outcome == Result::Outcome::eDraw)
    {
        m_p1->AddDraw();
        m_p2->AddDraw();
    }

    std::cout << "Матч завершён\n";
    return true;
}

void Match::PrintState() const
{
    std::cout << "Матч{" << (m_p1 != nullptr ? m_p1->GetName() : "null") << " против "
              << (m_p2 != nullptr ? m_p2->GetName() : "null") << "} состояние=" << ToString(m_state)
              << " результат=" << (m_result.IsSet() ? "задан" : "нет") << "\n";
}

bool Match::HasResult() const
{
    return m_result.IsSet();
}

Result::Outcome Match::GetOutcome() const
{
    return m_result.Get();
}
