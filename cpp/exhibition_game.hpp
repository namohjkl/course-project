#pragma once

#include "base_game.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

// Показательная / дружеская партия без турнирных часов.
// Наследуется ТОЛЬКО от BaseGame и НЕ реализует ITimedGame —
// используется для демонстрации dynamic_cast<ITimedGame*>.
class ExhibitionGame final : public BaseGame
{
private:
    std::string m_hostName{ "Grandmaster Demo" };
    int m_boardSize{ 8 };

public:
    ExhibitionGame(std::string_view title,
                   std::shared_ptr<Ruleset> ruleset,
                   std::string_view hostName,
                   int boardSize = 8);
    ExhibitionGame(const ExhibitionGame& other)                = default;
    ExhibitionGame(ExhibitionGame&& other) noexcept            = default;
    ExhibitionGame& operator=(const ExhibitionGame& other)     = default;
    ExhibitionGame& operator=(ExhibitionGame&& other) noexcept = default;
    ~ExhibitionGame() noexcept override;

    [[nodiscard]] int GetBoardSize() const override;
    [[nodiscard]] double GetDrawPoints() const override;
    [[nodiscard]] std::unique_ptr<BaseGame> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
};

} // namespace tournament
