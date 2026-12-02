//
// ФАЙЛ player.cpp
//
#include "player.hpp"

#include <iostream>

namespace tournament
{

Player::Player()
{
    std::cout << "[конструктор] Создан игрок: " << m_name << "\n";
}

Player::Player(std::string_view name)
    : m_name{ name }
{
    if (m_name.empty())
    {
        std::cout << "[правило] Имя игрока не может быть пустым, используется \"" << BASE_NAME << "\"\n";
        m_name = BASE_NAME;
    }
    std::cout << "[конструктор] Создан игрок: " << m_name << "\n";
}

Player::~Player()
{
    std::cout << "[деструктор] Уничтожен игрок: " << m_name << "\n";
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
    std::cout << "Игрок{" << m_name << "} В:" << m_wins << " Н:" << m_draws << " П:" << m_losses
              << " очки=" << GetPoints() << "\n";
}

} // namespace tournament
