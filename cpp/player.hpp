#pragma once

#include <string>
#include <string_view>

class Player
{
private:
    std::string m_name{};
    int m_wins{ 0 };
    int m_draws{ 0 };
    int m_losses{ 0 };

public:
    Player() = default;
    explicit Player(std::string_view name);
    ~Player();

    [[nodiscard]] std::string_view GetName() const;

    void AddWin();
    void AddDraw();
    void AddLoss();

    void PrintBrief() const;
};
