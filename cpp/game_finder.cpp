#include "game_finder.hpp"

namespace tournament
{

const BaseGame* FindGame(const GameList& games, std::string_view title)
{
    for (const auto& game : games)
    {
        if (game && game->GetTitle() == title)
        {
            return game.get();
        }
    }
    return nullptr;
}

const BaseGame* FindGame(const GameList& games, int gameId)
{
    for (const auto& game : games)
    {
        if (game && game->GetGameId() == gameId)
        {
            return game.get();
        }
    }
    return nullptr;
}

} // namespace tournament
