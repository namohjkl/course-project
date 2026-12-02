#include "base_game.hpp"
#include "tournament_catalog.hpp"

#include <iostream>
#include <utility>

namespace tournament
{

int BaseGame::NextGameId()
{
    return ++m_lastGameId;
}

int BaseGame::GetCreatedCount()
{
    return m_lastGameId;
}

BaseGame::BaseGame()
    : m_gameId{ NextGameId() }
    , m_title{ "Игра по умолчанию" }
    , m_ruleset{ std::make_shared<Ruleset>() }
{
    std::cout << "[конструктор] BaseGame() #" << m_gameId << ": " << m_title << "\n";
}

BaseGame::BaseGame(std::string_view title, std::shared_ptr<Ruleset> ruleset)
    : m_gameId{ NextGameId() }
    , m_title{ title.empty() ? "Без названия" : std::string{ title } }
    , m_ruleset{ ruleset ? std::move(ruleset) : std::make_shared<Ruleset>() }
{
    std::cout << "[конструктор] BaseGame(параметры) #" << m_gameId << ": " << m_title << "\n";
}

BaseGame::BaseGame(const BaseGame& other)
    : m_gameId{ NextGameId() }
    , m_title{ other.m_title }
    , m_ruleset{ other.m_ruleset ? std::make_shared<Ruleset>(*other.m_ruleset)
                                 : std::make_shared<Ruleset>() }
{
    std::cout << "[конструктор] BaseGame(глубокая копия) #" << m_gameId << " из #" << other.m_gameId << "\n";
}

BaseGame::BaseGame(BaseGame&& other) noexcept
    : m_gameId{ other.m_gameId }
    , m_title{ std::move(other.m_title) }
    , m_ruleset{ std::move(other.m_ruleset) }
{
    other.m_gameId = 0;
    std::cout << "[конструктор] BaseGame(перемещение) #" << m_gameId << ": " << m_title << "\n";
}

BaseGame& BaseGame::operator=(const BaseGame& other)
{
    if (this == &other)
    {
        return *this;
    }

    m_title = other.m_title;
    m_ruleset = other.m_ruleset ? std::make_shared<Ruleset>(*other.m_ruleset)
                                : std::make_shared<Ruleset>();
    return *this;
}

BaseGame& BaseGame::operator=(BaseGame&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    m_gameId = other.m_gameId;
    m_title = std::move(other.m_title);
    m_ruleset = std::move(other.m_ruleset);
    other.m_gameId = 0;
    return *this;
}

BaseGame::~BaseGame() noexcept
{
    std::cout << "[деструктор] ~BaseGame #" << m_gameId << ": " << m_title << "\n";
}

std::shared_ptr<Ruleset> BaseGame::ShareRuleset() const
{
    return m_ruleset;
}

std::string BaseGame::FormatHeader() const
{
    return "#" + std::to_string(m_gameId) + " " + m_title + " [" + GetRulesetText() + "]";
}

int BaseGame::GetGameId() const
{
    return m_gameId;
}

std::string_view BaseGame::GetTitle() const
{
    return m_title;
}

std::string BaseGame::GetRulesetText() const
{
    return m_ruleset ? m_ruleset->Format() : "без регламента";
}

std::string BaseGame::GetCategory() const
{
    return "Базовая настольная игра (раннее связывание: BaseGame::GetCategory)";
}

void BaseGame::UpdateRuleset(std::string_view newCode, int newMinutes)
{
    if (m_ruleset)
    {
        m_ruleset->SetCode(newCode);
        m_ruleset->SetMinutesPerPlayer(newMinutes);
    }
}

void BaseGame::RegisterIn(TournamentCatalog& catalog) const
{
    catalog.Record(*this);
}

std::string BaseGame::Describe() const
{
    return FormatHeader() + ", доска " + std::to_string(GetBoardSize()) + "x"
           + std::to_string(GetBoardSize());
}

std::ostream& operator<<(std::ostream& out, const BaseGame& game)
{
    return out << game.Describe();
}

} // namespace tournament
