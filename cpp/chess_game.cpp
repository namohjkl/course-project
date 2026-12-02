#include "chess_game.hpp"
#include "tournament_exceptions.hpp"

#include <iostream>
#include <utility>

namespace tournament
{

ChessGame::ChessGame()
    : BaseGame{ "Шахматы", std::make_shared<Ruleset>("FIDE-STD", 15) }
{
    std::cout << "[конструктор] ChessGame() #" << GetGameId() << "\n";
}

ChessGame::ChessGame(std::string_view title,
                     std::shared_ptr<Ruleset> ruleset,
                     std::string_view timeControl,
                     bool allowDraw)
    : BaseGame{ title, std::move(ruleset) }
    , m_timeControl{ timeControl.empty() ? "15+10" : std::string{ timeControl } }
    , m_allowDraw{ allowDraw }
{
    std::cout << "[конструктор] ChessGame(параметры) #" << GetGameId() << " (" << m_timeControl << ")\n";
}

ChessGame::ChessGame(const ChessGame& other)
    : BaseGame{ other }
    , m_timeControl{ other.m_timeControl }
    , m_allowDraw{ other.m_allowDraw }
    , m_clockRunning{ false }
{
    std::cout << "[конструктор] ChessGame(глубокая копия) #" << GetGameId() << "\n";
}

ChessGame::ChessGame(ChessGame&& other) noexcept
    : BaseGame{ std::move(other) }
    , m_timeControl{ std::move(other.m_timeControl) }
    , m_allowDraw{ other.m_allowDraw }
    , m_clockRunning{ other.m_clockRunning }
{
    other.m_clockRunning = false;
    std::cout << "[конструктор] ChessGame(перемещение) #" << GetGameId() << "\n";
}

ChessGame& ChessGame::operator=(const ChessGame& other)
{
    if (this == &other)
    {
        return *this;
    }

    BaseGame::operator=(other);
    m_timeControl = other.m_timeControl;
    m_allowDraw = other.m_allowDraw;
    m_clockRunning = false;
    return *this;
}

ChessGame& ChessGame::operator=(ChessGame&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    BaseGame::operator=(std::move(other));
    m_timeControl = std::move(other.m_timeControl);
    m_allowDraw = other.m_allowDraw;
    m_clockRunning = other.m_clockRunning;
    other.m_clockRunning = false;
    return *this;
}

ChessGame::~ChessGame() noexcept
{
    std::cout << "[деструктор] ~ChessGame #" << GetGameId() << " (" << m_timeControl << ")\n";
}

ChessGame& ChessGame::SetTimeControl(std::string_view timeControl)
{
    if (!timeControl.empty())
    {
        m_timeControl = std::string{ timeControl };
    }
    return *this;
}

ChessGame ChessGame::ShallowCopy() const
{
    return ChessGame{ GetTitle(), ShareRuleset(), m_timeControl, m_allowDraw };
}

std::string_view ChessGame::GetTimeControl() const
{
    return m_timeControl;
}

bool ChessGame::IsDrawAllowed() const
{
    return m_allowDraw;
}

std::string ChessGame::GetCategory() const
{
    return "Шахматная дисциплина (ChessGame::GetCategory)";
}

int ChessGame::GetBoardSize() const
{
    return 8;
}

double ChessGame::GetDrawPoints() const
{
    return m_allowDraw ? 0.5 : 0.0;
}

std::unique_ptr<BaseGame> ChessGame::Clone() const
{
    return std::make_unique<ChessGame>(*this);
}

std::string ChessGame::Describe() const
{
    return BaseGame::Describe() + ", контроль=" + m_timeControl
           + ", ничья=" + (m_allowDraw ? "да" : "нет");
}

std::string ChessGame::GetClockSpec() const
{
    return "Шахматные часы Фишера (" + m_timeControl + ")";
}

void ChessGame::StartClock(std::string_view roundLabel)
{
    if (m_clockRunning)
    {
        throw MatchStateError{ "часы уже запущены для «" + std::string{ GetTitle() } + "»" };
    }
    m_clockRunning = true;
    std::cout << "[часы] Запущены " << GetClockSpec() << " для «" << GetTitle()
              << "» (" << roundLabel << ")\n";
}

bool ChessGame::IsClockRunning() const
{
    return m_clockRunning;
}

void ChessGame::StopClock()
{
    if (!m_clockRunning)
    {
        throw MatchStateError{ "часы не запущены для «" + std::string{ GetTitle() } + "»" };
    }
    m_clockRunning = false;
    std::cout << "[часы] Остановлены часы для «" << GetTitle() << "»\n";
}

bool ChessGame::operator==(const ChessGame& other) const
{
    return GetTitle() == other.GetTitle() && m_timeControl == other.m_timeControl
           && m_allowDraw == other.m_allowDraw;
}

} // namespace tournament
