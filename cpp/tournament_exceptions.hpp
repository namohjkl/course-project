#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace tournament
{

// Базовое исключение предметной области (ошибки времени выполнения турнира).
class TournamentError : public std::runtime_error
{
public:
    explicit TournamentError(const std::string& message)
        : std::runtime_error{ message }
    {}
};

// Нарушение жизненного цикла матча или состояния турнирных часов.
class MatchStateError : public TournamentError
{
public:
    explicit MatchStateError(std::string_view details)
        : TournamentError{ "Match state violation: " + std::string{ details } }
    {}
};

// Нарушение правил состава участников (пустой указатель, выбывший игрок, игра с самим собой).
class InvalidParticipantError : public std::logic_error
{
public:
    explicit InvalidParticipantError(std::string_view details)
        : std::logic_error{ "Invalid participant: " + std::string{ details } }
    {}
};

} // namespace tournament
