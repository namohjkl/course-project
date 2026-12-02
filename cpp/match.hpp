//
// ФАЙЛ match.hpp
//
#pragma once

#include "player.hpp"
#include "result.hpp"

#include <memory>

namespace tournament
{

class Match
{
public:
    enum class State
    {
        ePlanned,
        eInProgress,
        eFinished
    };

private:
    // агрегация: матч игроками не владеет и не продлевает им жизнь,
    // перед использованием проверяет через lock(), что игрок ещё существует
    std::weak_ptr<Player> m_first{};
    std::weak_ptr<Player> m_second{};

    State m_state{ State::ePlanned };

    // композиция: поле по значению, живёт ровно столько, сколько матч
    Result m_result{};

public:
    Match(const std::shared_ptr<Player>& first, const std::shared_ptr<Player>& second);

    Match()                        = delete;
    Match(const Match&)            = delete;
    Match(Match&&)                 = delete;
    Match& operator=(const Match&) = delete;
    Match& operator=(Match&&)      = delete;
    ~Match() noexcept;

    // ePlanned -> eInProgress (при нарушении правила бросает MatchStateError / InvalidParticipantError)
    void Start();

    // eInProgress -> eFinished + однократное обновление статистики (строгая гарантия безопасности)
    void Finish(Result::Outcome outcome);

    void PrintState() const;

    [[nodiscard]] State GetState() const
    {
        return m_state;
    }

    // доступ к части только через методы целого
    [[nodiscard]] bool HasResult() const
    {
        return m_result.IsSet();
    }

    [[nodiscard]] Result::Outcome GetOutcome() const
    {
        return m_result.Get();
    }

    [[nodiscard]] static const char* ToString(State state);
};

} // namespace tournament
