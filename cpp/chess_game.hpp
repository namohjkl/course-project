#pragma once

#include "base_game.hpp"
#include "i_timed_game.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Множественное наследование: абстрактный базовый класс BaseGame + интерфейс ITimedGame.
class ChessGame : public BaseGame, public ITimedGame
{
private:
    std::string m_timeControl{ "15+10" };
    bool m_allowDraw{ true };
    bool m_clockRunning{ false };

public:
    ChessGame();
    ChessGame(std::string_view title,
              std::shared_ptr<Ruleset> ruleset,
              std::string_view timeControl,
              bool allowDraw = true);
    ChessGame(const ChessGame& other);
    ChessGame(ChessGame&& other) noexcept;
    ChessGame& operator=(const ChessGame& other);
    ChessGame& operator=(ChessGame&& other) noexcept;
    ~ChessGame() noexcept override;

    ChessGame& SetTimeControl(std::string_view timeControl);
    [[nodiscard]] ChessGame ShallowCopy() const;

    [[nodiscard]] std::string_view GetTimeControl() const;
    [[nodiscard]] bool IsDrawAllowed() const;

    // Сравнение двух шахматных игр по содержимому (в C++20 != выводится из == автоматически).
    [[nodiscard]] bool operator==(const ChessGame& other) const;

    // Невиртуальный метод: скрывает BaseGame::GetCategory() (демонстрация раннего связывания).
    [[nodiscard]] std::string GetCategory() const;

    // Методы BaseGame (позднее связывание)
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
