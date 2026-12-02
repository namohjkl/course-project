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
    std::cout << "[catalog:" << m_name << "] registered: " << game.Describe() << "\n";
}

void TournamentCatalog::PrintAll() const
{
    std::cout << "Catalog '" << m_name << "' (" << m_entries.size() << " games):\n";
    for (std::size_t i = 0; i < m_entries.size(); ++i)
    {
        std::cout << "  " << (i + 1) << ". " << m_entries[i] << "\n";
    }
}

} // namespace tournament
