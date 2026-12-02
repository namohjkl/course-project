#include "chess_game.hpp"
#include "tournament_exceptions.hpp"

#include <iostream>
#include <utility>

namespace tournament
{

ChessGame::ChessGame()
    : BaseGame{ "Chess", std::make_shared<Ruleset>("FIDE-STD", 15) }
{
    std::cout << "[ctor] ChessGame() #" << GetGameId() << "\n";
}

ChessGame::ChessGame(std::string_view title,
                     std::shared_ptr<Ruleset> ruleset,
                     std::string_view timeControl,
                     bool allowDraw)
    : BaseGame{ title, std::move(ruleset) }
    , m_timeControl{ timeControl.empty() ? "15+10" : std::string{ timeControl } }
    , m_allowDraw{ allowDraw }
{
    std::cout << "[ctor] ChessGame(params) #" << GetGameId() << " (" << m_timeControl << ")\n";
}

ChessGame::ChessGame(const ChessGame& other)
    : BaseGame{ other }
    , m_timeControl{ other.m_timeControl }
    , m_allowDraw{ other.m_allowDraw }
    , m_clockRunning{ false }
{
    std::cout << "[ctor] ChessGame(copy deep) #" << GetGameId() << "\n";
}

ChessGame::ChessGame(ChessGame&& other) noexcept
    : BaseGame{ std::move(other) }
    , m_timeControl{ std::move(other.m_timeControl) }
    , m_allowDraw{ other.m_allowDraw }
    , m_clockRunning{ other.m_clockRunning }
{
    other.m_clockRunning = false;
    std::cout << "[ctor] ChessGame(move) #" << GetGameId() << "\n";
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
    std::cout << "[dtor] ~ChessGame #" << GetGameId() << " (" << m_timeControl << ")\n";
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

bool ChessGame::operator==(const ChessGame& other) const
{
    return GetTitle() == other.GetTitle()
           && m_timeControl == other.m_timeControl
           && m_allowDraw == other.m_allowDraw;
}

std::string ChessGame::GetCategory() const
{
    return "Chess discipline (ChessGame::GetCategory)";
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
    return BaseGame::Describe() + ", chess control=" + m_timeControl
           + ", draw=" + (m_allowDraw ? "yes" : "no");
}

std::string ChessGame::GetClockSpec() const
{
    return "Chess Fischer clock (" + m_timeControl + ")";
}

void ChessGame::StartClock(std::string_view roundLabel)
{
    if (m_clockRunning)
    {
        throw MatchStateError{ "clock is already running for '" + std::string{ GetTitle() } + "'" };
    }
    m_clockRunning = true;
    std::cout << "[clock] Started " << GetClockSpec() << " for " << GetTitle()
              << " (" << roundLabel << ")\n";
}

bool ChessGame::IsClockRunning() const
{
    return m_clockRunning;
}

void ChessGame::StopClock()
{
    if (!m_clockRunning)
    {
        throw MatchStateError{ "clock is not running for '" + std::string{ GetTitle() } + "'" };
    }
    m_clockRunning = false;
    std::cout << "[clock] Stopped clock for " << GetTitle() << "\n";
}

} // namespace tournament
