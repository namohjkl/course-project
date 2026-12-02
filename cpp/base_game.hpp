#pragma once

#include "ruleset.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace tournament
{

class TournamentCatalog;

// Абстрактный базовый класс иерархии игр (маска Base*).
// Реализует правило пяти: глубокое копирование m_ruleset, перемещение и виртуальный деструктор.
class BaseGame
{
private:
    inline static int m_lastGameId{ 0 };

    int m_gameId{ 0 };
    std::string m_title{ "UnnamedGame" };
    std::shared_ptr<Ruleset> m_ruleset{};

protected:
    // Конструкторы и присваивание protected, чтобы исключить срезку (slicing) снаружи.
    BaseGame();
    BaseGame(std::string_view title, std::shared_ptr<Ruleset> ruleset);
    BaseGame(const BaseGame& other);
    BaseGame(BaseGame&& other) noexcept;
    BaseGame& operator=(const BaseGame& other);
    BaseGame& operator=(BaseGame&& other) noexcept;

    // Доступ к общему регламенту для демонстрации поверхностного копирования наследниками.
    [[nodiscard]] std::shared_ptr<Ruleset> ShareRuleset() const;

    // protected-метод: нужен наследникам для сборки описания, но не является частью внешнего API.
    [[nodiscard]] std::string FormatHeader() const;

public:
    virtual ~BaseGame() noexcept;

    [[nodiscard]] static int NextGameId();
    [[nodiscard]] static int GetCreatedCount();

    [[nodiscard]] int GetGameId() const;
    [[nodiscard]] std::string_view GetTitle() const;
    [[nodiscard]] std::string GetRulesetText() const;

    // Невиртуальный метод: для демонстрации раннего связывания (выбор по типу указателя).
    [[nodiscard]] std::string GetCategory() const;

    void UpdateRuleset(std::string_view newCode, int newMinutes);

    // Передача текущего объекта (*this) другому объекту.
    void RegisterIn(TournamentCatalog& catalog) const;

    // Чисто виртуальные методы (делают класс абстрактным).
    [[nodiscard]] virtual int GetBoardSize() const = 0;
    [[nodiscard]] virtual double GetDrawPoints() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseGame> Clone() const = 0;

    // Виртуальный метод с реализацией по умолчанию.
    [[nodiscard]] virtual std::string Describe() const;
};

// Оператор вывода в поток для иерархии BaseGame (без friend: вызывает виртуальный Describe()).
std::ostream& operator<<(std::ostream& out, const BaseGame& game);

} // namespace tournament
