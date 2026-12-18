#include "base_game.hpp"
#include "checkers_game.hpp"
#include "chess_game.hpp"
#include "exhibition_game.hpp"
#include "match_record.hpp"
#include "ruleset.hpp"
#include "tournament_points.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace
{

enum class AwardIndex
{
    eWin  = 0,
    eDraw = 1,
    eLoss = 2
};

// std::array: фиксированный набор из 3 наград (размер известен на этапе компиляции).
const std::array<tournament::TournamentPoints, 3> OUTCOME_AWARDS{
    tournament::TournamentPoints{ 1, 0 }, // Победа: 1.0 очк.
    tournament::TournamentPoints{ 0, 1 }, // Ничья:  0.5 очк.
    tournament::TournamentPoints{ 0, 0 }  // Поражение: 0.0 очк.
};

tournament::TournamentPoints AwardFor(AwardIndex index)
{
    return OUTCOME_AWARDS[static_cast<std::size_t>(index)];
}

// std::span: одна функция без копирования работает с vector, его срезом и array.
tournament::TournamentPoints SumPoints(std::span<const tournament::TournamentPoints> values)
{
    return std::accumulate(values.begin(), values.end(), tournament::TournamentPoints{});
}

} // namespace

int main()
{
    using tournament::AgreedDraw;
    using tournament::BaseGame;
    using tournament::CheckersGame;
    using tournament::ChessGame;
    using tournament::ExhibitionGame;
    using tournament::LambdaScorer;
    using tournament::MatchRecord;
    using tournament::MatchResolution;
    using tournament::NormalWin;
    using tournament::Overloaded;
    using tournament::Ruleset;
    using tournament::TechnicalForfeit;
    using tournament::TournamentJournal;
    using tournament::TournamentPoints;

    std::cout << std::boolalpha;

    // Обобщённая лямбда (параметр auto&&): печатает любой контейнер или представление (vector, list, array, views).
    auto printContainer = [](std::string_view label, auto&& container) {
        std::cout << label << ": [";
        bool first = true;
        for (const auto& item : container)
        {
            if (!first)
            {
                std::cout << ", ";
            }
            std::cout << item;
            first = false;
        }
        std::cout << "]\n";
    };

    std::cout << "=== 1. Контейнеры: vector<unique_ptr<BaseGame>>, array, list, map, span ===\n";
    // Перевод массива из п. 12 ЛР 4 на std::vector<std::unique_ptr<BaseGame>>:
    std::vector<std::unique_ptr<BaseGame>> games;
    games.push_back(std::make_unique<CheckersGame>(
        "Русские шашки", std::make_shared<Ruleset>("IDF-64", 15), "Русские", 8, true));
    games.push_back(std::make_unique<ExhibitionGame>(
        "Дружеский сеанс", std::make_shared<Ruleset>("SIMUL", 60), "ГМ Иванов", 8));
    games.push_back(std::make_unique<ChessGame>(
        "Классические шахматы", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true));
    games.push_back(std::make_unique<CheckersGame>(
        "Международные шашки", std::make_shared<Ruleset>("IDF-100", 20), "Международные", 10, true));

    // std::ranges::sort с лямбдой: сортировка игр по названию
    std::ranges::sort(games, [](const auto& left, const auto& right) {
        return left->GetTitle() < right->GetTitle();
    });
    std::cout << "Игры, отсортированные по названию (std::vector<unique_ptr<BaseGame>>):\n";
    for (const auto& game : games)
    {
        std::cout << "  " << *game << "\n";
    }

    // std::ranges::find_if с лямбдой: найти первую игру с доской 10x10
    if (const auto bigBoard = std::ranges::find_if(games, [](const auto& g) {
            return g->GetBoardSize() == 10;
        });
        bigBoard != games.end())
    {
        std::cout << "find_if (доска 10x10): " << **bigBoard << "\n";
    }

    // std::list: очередь ожидания на свободную доску (частые удаления из середины)
    std::list<std::string> waitlist{ "Алиса", "Борис", "Виктор", "Глеб", "Дарья" };
    if (const auto viktorIt = std::ranges::find(waitlist, std::string{ "Виктор" });
        viktorIt != waitlist.end())
    {
        std::cout << "find в std::list: найден «" << *viktorIt << "»\n";
    }
    // std::remove + erase для удаления выбывшего игрока Глеб
    {
        const auto removed = std::ranges::remove(waitlist, std::string{ "Глеб" });
        waitlist.erase(removed.begin(), removed.end());
    }
    printContainer("очередь после remove+erase «Глеб»", waitlist);

    // std::map: турнирная таблица очков по имени (упорядочен по ключу)
    std::map<std::string, TournamentPoints> standings{
        { "Виктор", TournamentPoints{ 1, 1 } },
        { "Алиса", TournamentPoints{ 2, 1 } },
    };
    standings["Борис"] += AwardFor(AwardIndex::eWin);
    standings["Борис"] += AwardFor(AwardIndex::eDraw);
    std::cout << "Турнирная таблица std::map (по алфавиту):\n";
    for (const auto& [name, pts] : standings)
    {
        std::cout << "  " << name << ": " << pts << "\n";
    }

    std::cout << "\n=== 2. Алгоритмы: min/max, copy/copy_if, remove_if, transform, views, any_of ===\n";
    std::vector<MatchRecord> records{
        { "Алиса",  "Классические шахматы", 3, 1, 45, false },
        { "Борис",  "Русские шашки",        2, 1, 22, false },
        { "Виктор", "Международные шашки",  1, 2, 31, false },
        { "Глеб",   "Классические шахматы", 0, 0, 12, true  },
        { "Дарья",  "Русские шашки",        2, 0, 18, false },
    };

    // std::ranges::copy: полная архивная копия до фильтрации
    std::vector<MatchRecord> archive;
    std::ranges::copy(records, std::back_inserter(archive));
    std::cout << "архив скопирован (std::ranges::copy): записей=" << archive.size() << "\n";

    // std::ranges::remove_if + erase: убрать дисквалифицированных участников
    {
        const auto dq = std::ranges::remove_if(records, [](const MatchRecord& r) {
            return r.disqualified;
        });
        records.erase(dq.begin(), dq.end());
    }
    std::cout << "записи после remove_if+erase дисквалифицированных: записей=" << records.size() << "\n";

    // std::ranges::min_element и std::ranges::max_element
    auto byDuration = [](const MatchRecord& a, const MatchRecord& b) {
        return a.durationMinutes < b.durationMinutes;
    };
    const auto shortest = std::ranges::min_element(records, byDuration);
    const auto longest  = std::ranges::max_element(records, byDuration);
    std::cout << "min_element (самая короткая партия): " << shortest->player << " (" << shortest->durationMinutes << " мин)\n";
    std::cout << "max_element (самая длинная партия):  " << longest->player << " (" << longest->durationMinutes << " мин)\n";

    // std::ranges::copy_if: отобрать лидеров (wins >= 2)
    std::vector<MatchRecord> leaders;
    std::ranges::copy_if(records, std::back_inserter(leaders), [](const MatchRecord& r) {
        return r.wins >= 2;
    });
    std::cout << "copy_if (побед >= 2): найдено=" << leaders.size() << "\n";

    // std::ranges::any_of: есть ли партия длиннее 40 минут
    const bool hasMarathon = std::ranges::any_of(records, [](const MatchRecord& r) {
        return r.durationMinutes > 40;
    });
    std::cout << "any_of (длительность > 40 мин): " << hasMarathon << "\n";

    // std::views::filter + std::views::transform (ленивое представление без копирования)
    auto longPlayerNames = records
        | std::views::filter([](const MatchRecord& r) { return r.durationMinutes >= 25; })
        | std::views::transform([](const MatchRecord& r) { return r.player; });
    printContainer("views::filter(>=25 мин) | views::transform(игрок)", longPlayerNames);

    // std::ranges::transform + std::span: расчёт очков и сумма для vector, среза и array
    std::vector<TournamentPoints> scoredPoints;
    std::ranges::transform(records, std::back_inserter(scoredPoints), [](const MatchRecord& r) {
        return AwardFor(AwardIndex::eWin) * r.wins + AwardFor(AwardIndex::eDraw) * r.draws;
    });
    printContainer("transform -> начисленные очки", scoredPoints);
    printContainer("std::array OUTCOME_AWARDS", OUTCOME_AWARDS);
    std::cout << "SumPoints(vector):         " << SumPoints(scoredPoints) << "\n";
    std::cout << "SumPoints(span.first(2)):  " << SumPoints(std::span{ scoredPoints }.first(2)) << "\n";
    std::cout << "SumPoints(std::array):     " << SumPoints(OUTCOME_AWARDS) << "\n";

    std::cout << "\n=== 3. std::variant + std::visit (MatchResolution) ===\n";
    std::vector<MatchResolution> resolutions{
        NormalWin{ "Алиса", 38, TournamentPoints{ 1, 0 } },
        AgreedDraw{ 27, TournamentPoints{ 0, 1 } },
        TechnicalForfeit{ "Глеб", "неявка через 15 мин" }
    };

    for (const MatchResolution& res : resolutions)
    {
        std::visit(Overloaded{
            [](const NormalWin& w) {
                std::cout << "  [Победа] победитель=" << w.winner << ", ходов=" << w.moves
                          << ", награда=" << w.award << "\n";
            },
            [](const AgreedDraw& d) {
                std::cout << "  [Ничья] ходов=" << d.moves << ", награда=" << d.award << "\n";
            },
            [](const TechnicalForfeit& f) {
                std::cout << "  [Техническое поражение] отсутствовал=" << f.absentPlayer
                          << ", причина=«" << f.reason << "»\n";
            }
        }, res);
    }

    // Обобщённая лямбда в std::visit: суммируем все награды, у которых есть поле award
    TournamentPoints totalAwarded{};
    for (const MatchResolution& res : resolutions)
    {
        std::visit([&totalAwarded](const auto& concrete) {
            if constexpr (requires { concrete.award; })
            {
                totalAwarded += concrete.award;
            }
        }, res);
    }
    std::cout << "Всего начислено через обобщённую лямбду + std::visit: " << totalAwarded << "\n";

    std::cout << "\n=== 4. Захваты лямбды: [по значению], [&по ссылке] и [this] ===\n";
    int minWins = 1;
    auto byValue = [minWins](const MatchRecord& r) { return r.wins >= minWins; };
    auto byRef   = [&minWins](const MatchRecord& r) { return r.wins >= minWins; };
    minWins = 3; // меняем переменную ПОСЛЕ создания лямбд

    std::cout << "После изменения minWins 1 -> 3:\n";
    std::cout << "  count_if с [minWins]  (захватил 1): " << std::ranges::count_if(records, byValue) << "\n";
    std::cout << "  count_if с [&minWins] (видит 3):    " << std::ranges::count_if(records, byRef) << "\n";

    TournamentJournal journal{ 25, records };
    std::cout << "  TournamentJournal::CountLongGames() [this] (>= " << journal.GetThreshold()
              << " мин): " << journal.CountLongGames() << "\n";

    std::cout << "\n=== 5. std::function в поле класса: смена поведения лямбдами ===\n";
    LambdaScorer scorer{ [](const MatchRecord& r) {
        return TournamentPoints{ 1, 0 } * r.wins + TournamentPoints{ 0, 1 } * r.draws;
    } };
    std::cout << "Классическая лямбда для Алисы (3 победы, 1 ничья): " << scorer.Evaluate(records[0]) << "\n";

    // Заменяем поведение другой лямбдой (система Бильбао: 3 за победу, 1 за ничью)
    scorer.SetFormula([](const MatchRecord& r) {
        return TournamentPoints{ 3, 0 } * r.wins + TournamentPoints{ 1, 0 } * r.draws;
    });
    std::cout << "Лямбда Бильбао для Алисы (3 победы, 1 ничья):      " << scorer.Evaluate(records[0]) << "\n";

    std::cout << "\n=== Завершение main ===\n";
    return 0;
}
