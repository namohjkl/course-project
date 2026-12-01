#include "player.hpp"

#include <iostream>

Player::Player(std::string_view name)
    : m_name{ name }
{
}

Player::~Player()
{
    std::cout << "[деструктор] Player уничтожен: " << (m_name.empty() ? "<без имени>" : m_name) << "\n";
}

std::string_view Player::GetName() const
{
    return m_name;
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
    std::cout << "Игрок{" << (m_name.empty() ? "<без имени>" : m_name)
              << "} В:" << m_wins << " Н:" << m_draws << " П:" << m_losses << "\n";
}
