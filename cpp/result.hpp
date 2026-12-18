//
// ФАЙЛ result.hpp
//
#pragma once

namespace tournament
{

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
    Result();

    Result(const Result&)            = delete;
    Result(Result&&)                 = delete;
    Result& operator=(const Result&) = delete;
    Result& operator=(Result&&)      = delete;
    ~Result() noexcept;

    // фиксирует исход; зафиксированный результат изменить нельзя
    bool Record(Outcome outcome);

    [[nodiscard]] Outcome Get() const
    {
        return m_outcome;
    }

    [[nodiscard]] bool IsSet() const
    {
        return m_outcome != Outcome::eNone;
    }

    [[nodiscard]] static const char* ToString(Outcome outcome);
};

} // namespace tournament
