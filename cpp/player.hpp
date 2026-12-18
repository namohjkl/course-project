//
// ФАЙЛ player.hpp
//
#pragma once

#include <string>
#include <string_view>

namespace tournament
{

class Player
{
private:
    static constexpr auto BASE_NAME = "безымянный";

    std::string m_name{ BASE_NAME };
    int m_wins{ 0 };
    int m_draws{ 0 };
    int m_losses{ 0 };

public:
    // нужен для std::make_unique<Player[]>
    Player();
    explicit Player(std::string_view name);

    Player(const Player&)            = delete;
    Player(Player&&)                 = delete;
    Player& operator=(const Player&) = delete;
    Player& operator=(Player&&)      = delete;
    ~Player() noexcept;

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] int GetWins() const
    {
        return m_wins;
    }

    [[nodiscard]] int GetDraws() const
    {
        return m_draws;
    }

    [[nodiscard]] int GetLosses() const
    {
        return m_losses;
    }

    [[nodiscard]] double GetPoints() const;

    void AddWin();
    void AddDraw();
    void AddLoss();

    void PrintBrief() const;
};

} // namespace tournament
