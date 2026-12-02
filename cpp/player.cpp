//
// ФАЙЛ player.cpp
//
#include "player.hpp"

#include <iostream>

namespace tournament
{

Player::Player()
{
    std::cout << "[ctor] Player created: " << m_name << "\n";
}

Player::Player(std::string_view name)
    : m_name{ name }
{
    if (m_name.empty())
    {
        std::cout << "[rule] Player name must not be empty, \"" << BASE_NAME << "\" is used\n";
        m_name = BASE_NAME;
    }
    std::cout << "[ctor] Player created: " << m_name << "\n";
}

Player::~Player()
{
    std::cout << "[dtor] Player destroyed: " << m_name << "\n";
}

double Player::GetPoints() const
{
    return m_wins + 0.5 * m_draws;
}

void Player::AddWin()
{
    ++m_wins;
}

void Player::AddDraw()
{
    ++m_draws;
}

void Player::AddLoss()
{
    ++m_losses;
}

void Player::PrintBrief() const
{
    std::cout << "Player{" << m_name << "} W:" << m_wins << " D:" << m_draws << " L:" << m_losses
              << " points=" << GetPoints() << "\n";
}

} // namespace tournament
