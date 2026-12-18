#pragma once

#include "base_game.hpp"
#include "i_timed_game.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Множественное наследование: final-наследник BaseGame + интерфейс ITimedGame.
class CheckersGame final : public BaseGame, public ITimedGame
{
private:
    std::string m_variant{ "Russian" };
    int m_boardSize{ 8 };
    bool m_mandatoryCapture{ true };
    bool m_clockRunning{ false };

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
    ~CheckersGame() noexcept override;

    [[nodiscard]] std::string_view GetVariant() const;
    [[nodiscard]] bool IsMandatoryCapture() const;

    // Методы BaseGame
    [[nodiscard]] int GetBoardSize() const override;
    [[nodiscard]] double GetDrawPoints() const override;
    [[nodiscard]] std::unique_ptr<BaseGame> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    // Контракт интерфейса ITimedGame
    [[nodiscard]] std::string GetClockSpec() const override;
    void StartClock(std::string_view roundLabel) override;
    [[nodiscard]] bool IsClockRunning() const override;
    void StopClock() override;
};

} // namespace tournament
