#pragma once

#include "i_timed_game.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tournament
{

// Шаблонный класс целиком в заголовочном файле.
// Ограничение концептом std::derived_from: принимает только типы, реализующие ITimedGame.
template <typename T>
    requires std::derived_from<T, ITimedGame>
class TimedArena
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_games{};

public:
    explicit TimedArena(std::string_view name)
        : m_name{ name.empty() ? "Main Arena" : std::string{ name } }
    {}

    // Нешаблонные методы (зависят только от параметра класса T)
    void Add(std::unique_ptr<T> game)
    {
        if (game)
        {
            m_games.push_back(std::move(game));
        }
    }

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_games.size();
    }

    [[nodiscard]] T& operator[](std::size_t index)
    {
        return *m_games.at(index);
    }

    [[nodiscard]] const T& operator[](std::size_t index) const
    {
        return *m_games.at(index);
    }

    [[nodiscard]] std::size_t CountRunningClocks() const
    {
        std::size_t running = 0;
        for (const auto& game : m_games)
        {
            if (game->IsClockRunning())
            {
                ++running;
            }
        }
        return running;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_games, {});
    }

    // Шаблонный метод: собственный параметр U, помимо параметра класса T.
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(TimedArena<U>& other)
    {
        for (auto& game : other.ReleaseAll())
        {
            m_games.push_back(std::move(game));
        }
    }
};

} // namespace tournament
