#include "exhibition_game.hpp"

#include <iostream>
#include <utility>

namespace tournament
{

ExhibitionGame::ExhibitionGame(std::string_view title,
                               std::shared_ptr<Ruleset> ruleset,
                               std::string_view hostName,
                               int boardSize)
    : BaseGame{ title, std::move(ruleset) }
    , m_hostName{ hostName.empty() ? "Club Host" : std::string{ hostName } }
    , m_boardSize{ boardSize == 10 ? 10 : 8 }
{
    std::cout << "[ctor] ExhibitionGame #" << GetGameId() << " (host=" << m_hostName << ")\n";
}

ExhibitionGame::~ExhibitionGame() noexcept
{
    std::cout << "[dtor] ~ExhibitionGame #" << GetGameId() << "\n";
}

int ExhibitionGame::GetBoardSize() const
{
    return m_boardSize;
}

double ExhibitionGame::GetDrawPoints() const
{
    return 0.0;
}

std::unique_ptr<BaseGame> ExhibitionGame::Clone() const
{
    return std::make_unique<ExhibitionGame>(*this);
}

std::string ExhibitionGame::Describe() const
{
    return BaseGame::Describe() + ", exhibition (no clock), host=" + m_hostName;
}

} // namespace tournament
