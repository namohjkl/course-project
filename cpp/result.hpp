#pragma once

class Result
{
public:
    enum class Outcome
    {
        eNone,
        eFirstWin,
        eSecondWin,
        eDraw
    };

private:
    Outcome m_outcome{ Outcome::eNone };

public:
    Result() = default;
    ~Result();

    void Reset();
    void Set(Outcome outcome);

    [[nodiscard]] Outcome Get() const;
    [[nodiscard]] bool IsSet() const;
};
