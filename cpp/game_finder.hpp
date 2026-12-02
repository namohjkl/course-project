#pragma once

#include "base_game.hpp"

#include <memory>
#include <string_view>
#include <vector>

namespace tournament
{

using GameList = std::vector<std::unique_ptr<BaseGame>>;

// Перегрузка функций: одно имя FindGame, разные типы параметров.
[[nodiscard]] const BaseGame* FindGame(const GameList& games, std::string_view title);
[[nodiscard]] const BaseGame* FindGame(const GameList& games, int gameId);

} // namespace tournament
