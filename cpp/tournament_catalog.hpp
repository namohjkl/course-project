#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace tournament
{

class BaseGame;

// Правило нуля: хранит std::string и std::vector<std::string>.
class TournamentCatalog
{
private:
    std::string m_name{ "Club Tournament" };
    std::vector<std::string> m_entries{};

public:
    explicit TournamentCatalog(std::string_view name);

    void Record(const BaseGame& game);
    void PrintAll() const;
};

} // namespace tournament
