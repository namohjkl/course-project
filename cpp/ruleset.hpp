#pragma once

#include <string>
#include <string_view>

namespace tournament
{

// Правило нуля: поля std::string и int сами корректно копируются и освобождаются.
class Ruleset
{
private:
    std::string m_code{ "STD-00" };
    int m_minutesPerPlayer{ 15 };

public:
    Ruleset() = default;
    Ruleset(std::string_view code, int minutesPerPlayer);

    [[nodiscard]] std::string_view GetCode() const;
    [[nodiscard]] int GetMinutesPerPlayer() const;

    void SetCode(std::string_view code);
    void SetMinutesPerPlayer(int minutesPerPlayer);

    [[nodiscard]] std::string Format() const;
};

} // namespace tournament
