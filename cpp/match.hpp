#pragma once

#include "player.hpp"
#include "result.hpp"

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
    Player* m_p1{ nullptr }; // aggregation: players are created outside
    Player* m_p2{ nullptr }; // aggregation
    State m_state{ State::ePlanned };

    Result m_result{}; // composition: part of the match

public:
    Match(Player* p1, Player* p2);
    ~Match();

    // Planned -> InProgress
    bool Start();

    // InProgress -> Finished, updates players' statistics
    bool Finish(Result::Outcome outcome);

    void PrintState() const;

    // the part is reachable only through the methods of the whole
    [[nodiscard]] bool HasResult() const;
    [[nodiscard]] Result::Outcome GetOutcome() const;
};
