#pragma once

#include "base_game.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Наследник 1: Шахматы. Переопределяет Describe() с вызовом BaseGame::Describe().
// Реализует правило пяти и поддерживает как глубокое копирование (копирующий конструктор, Clone),
// так и поверхностное (ShallowCopy, разделяющее shared_ptr<Ruleset>).
class ChessGame : public BaseGame
{
private:
    std::string m_timeControl{ "15+10" };
    bool m_allowDraw{ true };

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
    ~ChessGame() override;

    // Возврат *this для цепочки вызовов и демонстрации this.
    ChessGame& SetTimeControl(std::string_view timeControl);

    // Поверхностная копия: новый ChessGame делит тот же std::shared_ptr<Ruleset>.
    [[nodiscard]] ChessGame ShallowCopy() const;

    [[nodiscard]] std::string_view GetTimeControl() const;
    [[nodiscard]] bool IsDrawAllowed() const;

    [[nodiscard]] int GetBoardSize() const override;
    [[nodiscard]] double GetDrawPoints() const override;
    [[nodiscard]] std::unique_ptr<BaseGame> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
};

} // namespace tournament
