#pragma once

#include "base_game.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Наследник 2: Шашки. Помечен final — дальнейшее наследование запрещено.
// Переопределяет Describe() полностью, без вызова BaseGame::Describe() (используя protected FormatHeader()).
class CheckersGame final : public BaseGame
{
private:
    std::string m_variant{ "Russian" };
    int m_boardSize{ 8 };
    bool m_mandatoryCapture{ true };

public:
    CheckersGame();
    CheckersGame(std::string_view title,
                 std::shared_ptr<Ruleset> ruleset,
                 std::string_view variant,
                 int boardSize = 8,
                 bool mandatoryCapture = true);
    CheckersGame(const CheckersGame& other);
    CheckersGame(CheckersGame&& other) noexcept;
    CheckersGame& operator=(const CheckersGame& other);
    CheckersGame& operator=(CheckersGame&& other) noexcept;
    ~CheckersGame() override;

    [[nodiscard]] std::string_view GetVariant() const;
    [[nodiscard]] bool IsMandatoryCapture() const;

    [[nodiscard]] int GetBoardSize() const override;
    [[nodiscard]] double GetDrawPoints() const override;
    [[nodiscard]] std::unique_ptr<BaseGame> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
};

} // namespace tournament
