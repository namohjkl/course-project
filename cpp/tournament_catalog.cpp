#include "tournament_catalog.hpp"
#include "base_game.hpp"

#include <iostream>

namespace tournament
{

TournamentCatalog::TournamentCatalog(std::string_view name)
    : m_name{ name }
{}

void TournamentCatalog::Record(const BaseGame& game)
{
    m_entries.push_back(game.Describe());
    std::cout << "[каталог:" << m_name << "] зарегистрирована игра: " << game.Describe() << "\n";
}

void TournamentCatalog::PrintAll() const
{
    std::cout << "Каталог «" << m_name << "» (игр: " << m_entries.size() << "):\n";
    for (std::size_t i = 0; i < m_entries.size(); ++i)
    {
        std::cout << "  " << (i + 1) << ". " << m_entries[i] << "\n";
    }
}

} // namespace tournament
