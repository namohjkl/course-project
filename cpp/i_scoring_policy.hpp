#pragma once

#include <string_view>

namespace tournament
{

// Интерфейс (маска I*): контракт объекта поведения для расчёта турнирных очков.
class IScoringPolicy
{
public:
    virtual ~IScoringPolicy() noexcept = default;

    [[nodiscard]] virtual std::string_view GetPolicyName() const = 0;
    [[nodiscard]] virtual double WinPoints() const               = 0;
    [[nodiscard]] virtual double DrawPoints() const              = 0;
    [[nodiscard]] virtual double LossPoints() const              = 0;
};

} // namespace tournament
