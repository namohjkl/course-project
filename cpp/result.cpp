//
// ФАЙЛ result.cpp
//
#include "result.hpp"

#include <iostream>

namespace tournament
{

Result::Result()
{
    std::cout << "[конструктор] Создан результат\n";
}

Result::~Result() noexcept
{
    std::cout << "[деструктор] Уничтожен результат\n";
}

bool Result::Record(Outcome outcome)
{
    if (outcome == Outcome::eNone)
    {
        std::cout << "[правило] Нельзя зафиксировать пустой результат\n";
        return false;
    }
    if (IsSet())
    {
        std::cout << "[правило] Результат уже зафиксирован и не может быть изменён\n";
        return false;
    }
    m_outcome = outcome;
    return true;
}

const char* Result::ToString(Outcome outcome)
{
    switch (outcome)
    {
        case Outcome::eNone:      return "нет";
        case Outcome::eFirstWin:  return "победа первого";
        case Outcome::eSecondWin: return "победа второго";
        case Outcome::eDraw:      return "ничья";
    }
    return "неизвестно";
}

} // namespace tournament
