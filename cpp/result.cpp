#include "result.hpp"

#include <iostream>

Result::~Result()
{
    std::cout << "[деструктор] Result уничтожен\n";
}

void Result::Reset()
{
    m_outcome = Outcome::eNone;
}

void Result::Set(Outcome outcome)
{
    m_outcome = outcome;
}

Result::Outcome Result::Get() const
{
    return m_outcome;
}

bool Result::IsSet() const
{
    return m_outcome != Outcome::eNone;
}
