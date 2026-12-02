#include "game_finder.hpp"

#include <algorithm>

namespace tournament
{

const BaseGame* FindGame(const GameList& games, std::string_view title)
{
    const auto it = std::ranges::find_if(games, [title](const auto& game) {
        return game && game->GetTitle() == title;
    });
    return (it != games.end()) ? it->get() : nullptr;
}

const BaseGame* FindGame(const GameList& games, int gameId)
{
    const auto it = std::ranges::find_if(games, [gameId](const auto& game) {
        return game && game->GetGameId() == gameId;
    });
    return (it != games.end()) ? it->get() : nullptr;
}

} // namespace tournament
