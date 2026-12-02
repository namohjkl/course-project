//
// ФАЙЛ result.cpp
//
#include "result.hpp"

#include <iostream>

namespace tournament
{

Result::Result()
{
    std::cout << "[ctor] Result created\n";
}

Result::~Result() noexcept
{
    std::cout << "[dtor] Result destroyed\n";
}

bool Result::Record(Outcome outcome)
{
    if (outcome == Outcome::eNone)
    {
        std::cout << "[rule] Can't record an empty outcome\n";
        return false;
    }
    if (IsSet())
    {
        std::cout << "[rule] Result is already recorded and can't be changed\n";
        return false;
    }
    m_outcome = outcome;
    return true;
}

const char* Result::ToString(Outcome outcome)
{
    switch (outcome)
    {
        case Outcome::eNone:      return "None";
        case Outcome::eFirstWin:  return "FirstWin";
        case Outcome::eSecondWin: return "SecondWin";
        case Outcome::eDraw:      return "Draw";
    }
    return "Unknown";
}

} // namespace tournament
