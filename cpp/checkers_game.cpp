#include "checkers_game.hpp"

#include <iostream>
#include <utility>

namespace tournament
{

CheckersGame::CheckersGame()
    : BaseGame{ "Шашки", std::make_shared<Ruleset>("IDF-64", 10) }
{
    std::cout << "[конструктор] CheckersGame() #" << GetGameId() << "\n";
}

CheckersGame::CheckersGame(std::string_view title,
                           std::shared_ptr<Ruleset> ruleset,
                           std::string_view variant,
                           int boardSize,
                           bool mandatoryCapture)
    : BaseGame{ title, std::move(ruleset) }
    , m_variant{ variant.empty() ? "Русские" : std::string{ variant } }
    , m_boardSize{ boardSize == 10 ? 10 : 8 }
    , m_mandatoryCapture{ mandatoryCapture }
{
    std::cout << "[конструктор] CheckersGame(параметры) #" << GetGameId() << " (" << m_variant << ")\n";
}

CheckersGame::CheckersGame(const CheckersGame& other)
    : BaseGame{ other }
    , m_variant{ other.m_variant }
    , m_boardSize{ other.m_boardSize }
    , m_mandatoryCapture{ other.m_mandatoryCapture }
{
    std::cout << "[конструктор] CheckersGame(глубокая копия) #" << GetGameId() << "\n";
}

CheckersGame::CheckersGame(CheckersGame&& other) noexcept
    : BaseGame{ std::move(other) }
    , m_variant{ std::move(other.m_variant) }
    , m_boardSize{ other.m_boardSize }
    , m_mandatoryCapture{ other.m_mandatoryCapture }
{
    std::cout << "[конструктор] CheckersGame(перемещение) #" << GetGameId() << "\n";
}

CheckersGame& CheckersGame::operator=(const CheckersGame& other)
{
    if (this == &other)
    {
        return *this;
    }

    BaseGame::operator=(other);
    m_variant = other.m_variant;
    m_boardSize = other.m_boardSize;
    m_mandatoryCapture = other.m_mandatoryCapture;
    return *this;
}

CheckersGame& CheckersGame::operator=(CheckersGame&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    BaseGame::operator=(std::move(other));
    m_variant = std::move(other.m_variant);
    m_boardSize = other.m_boardSize;
    m_mandatoryCapture = other.m_mandatoryCapture;
    return *this;
}

CheckersGame::~CheckersGame()
{
    std::cout << "[деструктор] ~CheckersGame #" << GetGameId() << " (" << m_variant << ")\n";
}

std::string_view CheckersGame::GetVariant() const
{
    return m_variant;
}

bool CheckersGame::IsMandatoryCapture() const
{
    return m_mandatoryCapture;
}

int CheckersGame::GetBoardSize() const
{
    return m_boardSize;
}

double CheckersGame::GetDrawPoints() const
{
    return 0.5;
}

std::unique_ptr<BaseGame> CheckersGame::Clone() const
{
    return std::make_unique<CheckersGame>(*this);
}

// Переопределение полностью без вызова BaseGame::Describe(), с использованием protected FormatHeader().
std::string CheckersGame::Describe() const
{
    return "Шашки (" + m_variant + ", " + std::to_string(m_boardSize) + "x"
           + std::to_string(m_boardSize) + ", обязательное взятие="
           + (m_mandatoryCapture ? "да" : "нет") + ") | " + FormatHeader();
}

} // namespace tournament
