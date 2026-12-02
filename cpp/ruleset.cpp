#include "ruleset.hpp"

namespace tournament
{

Ruleset::Ruleset(std::string_view code, int minutesPerPlayer)
    : m_code{ code }
    , m_minutesPerPlayer{ minutesPerPlayer > 0 ? minutesPerPlayer : 1 }
{}

std::string_view Ruleset::GetCode() const
{
    return m_code;
}

int Ruleset::GetMinutesPerPlayer() const
{
    return m_minutesPerPlayer;
}

void Ruleset::SetCode(std::string_view code)
{
    if (!code.empty())
    {
        m_code = std::string{ code };
    }
}

void Ruleset::SetMinutesPerPlayer(int minutesPerPlayer)
{
    if (minutesPerPlayer > 0)
    {
        m_minutesPerPlayer = minutesPerPlayer;
    }
}

std::string Ruleset::Format() const
{
    return m_code + ", " + std::to_string(m_minutesPerPlayer) + " min";
}

} // namespace tournament
