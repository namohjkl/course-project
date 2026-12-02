#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace tournament
{

class TournamentError : public std::runtime_error
{
public:
    explicit TournamentError(const std::string& message)
        : std::runtime_error{ message }
    {}
};

class MatchStateError : public TournamentError
{
public:
    explicit MatchStateError(std::string_view details)
        : TournamentError{ "Нарушение состояния матча: " + std::string{ details } }
    {}
};

class InvalidParticipantError : public std::logic_error
{
public:
    explicit InvalidParticipantError(std::string_view details)
        : std::logic_error{ "Некорректный участник: " + std::string{ details } }
    {}
};

} // namespace tournament
