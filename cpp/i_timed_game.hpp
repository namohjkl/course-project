#pragma once

#include <string>
#include <string_view>

namespace tournament
{

// Интерфейс (маска I*): контракт игры с турнирными часами.
// Полей нет; только чисто виртуальные методы и виртуальный деструктор.
class ITimedGame
{
public:
    virtual ~ITimedGame() noexcept = default;

    [[nodiscard]] virtual std::string GetClockSpec() const = 0;
    virtual void StartClock(std::string_view roundLabel)   = 0;
    [[nodiscard]] virtual bool IsClockRunning() const      = 0;
    virtual void StopClock()                               = 0;
};

} // namespace tournament
