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
    tournament::TournamentPoints{ 1, 0 }, // Win:  1.0 pts
    tournament::TournamentPoints{ 0, 1 }, // Draw: 0.5 pts
    tournament::TournamentPoints{ 0, 0 }  // Loss: 0.0 pts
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

    std::cout << "=== 1. Containers: vector<unique_ptr<BaseGame>>, array, list, map, span ===\n";
    // Перевод массива из п. 12 ЛР 4 на std::vector<std::unique_ptr<BaseGame>>:
    std::vector<std::unique_ptr<BaseGame>> games;
    games.push_back(std::make_unique<CheckersGame>(
        "Russian Checkers", std::make_shared<Ruleset>("IDF-64", 15), "Russian", 8, true));
    games.push_back(std::make_unique<ExhibitionGame>(
        "Friendly Simul", std::make_shared<Ruleset>("SIMUL", 60), "GM Ivanov", 8));
    games.push_back(std::make_unique<ChessGame>(
        "Classic Chess", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true));
    games.push_back(std::make_unique<CheckersGame>(
        "International Checkers", std::make_shared<Ruleset>("IDF-100", 20), "International", 10, true));

    // std::ranges::sort с лямбдой: сортировка игр по названию
    std::ranges::sort(games, [](const auto& left, const auto& right) {
        return left->GetTitle() < right->GetTitle();
    });
    std::cout << "Games sorted by title (std::vector<unique_ptr<BaseGame>>):\n";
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
        std::cout << "find_if (board 10x10): " << **bigBoard << "\n";
    }

    // std::list: очередь ожидания на свободную доску (частые удаления из середины)
    std::list<std::string> waitlist{ "Alice", "Bob", "Carol", "Dave", "Eve" };
    if (const auto carolIt = std::ranges::find(waitlist, std::string{ "Carol" });
        carolIt != waitlist.end())
    {
        std::cout << "find in std::list: found '" << *carolIt << "'\n";
    }
    // std::remove + erase (аналог std::erase) для удаления выбывшего игрока Dave
    {
        const auto removed = std::ranges::remove(waitlist, std::string{ "Dave" });
        waitlist.erase(removed.begin(), removed.end());
    }
    printContainer("waitlist after remove+erase 'Dave'", waitlist);

    // std::map: турнирная таблица очков по имени (упорядочен по ключу)
    std::map<std::string, TournamentPoints> standings{
        { "Carol", TournamentPoints{ 1, 1 } },
        { "Alice", TournamentPoints{ 2, 1 } },
    };
    standings["Bob"] += AwardFor(AwardIndex::eWin);
    standings["Bob"] += AwardFor(AwardIndex::eDraw);
    std::cout << "std::map standings (alphabetical by key):\n";
    for (const auto& [name, pts] : standings)
    {
        std::cout << "  " << name << ": " << pts << "\n";
    }

    std::cout << "\n=== 2. Algorithms: min/max, copy/copy_if, remove_if, transform, views, any_of ===\n";
    std::vector<MatchRecord> records{
        { "Alice", "Classic Chess",          3, 1, 45, false },
        { "Bob",   "Russian Checkers",       2, 1, 22, false },
        { "Carol", "International Checkers", 1, 2, 31, false },
        { "Dave",  "Classic Chess",          0, 0, 12, true  },
        { "Eve",   "Russian Checkers",       2, 0, 18, false },
    };

    // std::ranges::copy: полная архивная копия до фильтрации
    std::vector<MatchRecord> archive;
    std::ranges::copy(records, std::back_inserter(archive));
    std::cout << "archive copied (std::ranges::copy): size=" << archive.size() << "\n";

    // std::ranges::remove_if + erase: убрать дисквалифицированных участников
    {
        const auto dq = std::ranges::remove_if(records, [](const MatchRecord& r) {
            return r.disqualified;
        });
        records.erase(dq.begin(), dq.end());
    }
    std::cout << "records after remove_if+erase disqualified: size=" << records.size() << "\n";

    // std::ranges::min_element и std::ranges::max_element
    auto byDuration = [](const MatchRecord& a, const MatchRecord& b) {
        return a.durationMinutes < b.durationMinutes;
    };
    const auto shortest = std::ranges::min_element(records, byDuration);
    const auto longest  = std::ranges::max_element(records, byDuration);
    std::cout << "min_element (shortest game): " << shortest->player << " (" << shortest->durationMinutes << " min)\n";
    std::cout << "max_element (longest game):  " << longest->player << " (" << longest->durationMinutes << " min)\n";

    // std::ranges::copy_if: отобрать лидеров (wins >= 2)
    std::vector<MatchRecord> leaders;
    std::ranges::copy_if(records, std::back_inserter(leaders), [](const MatchRecord& r) {
        return r.wins >= 2;
    });
    std::cout << "copy_if (wins >= 2): count=" << leaders.size() << "\n";

    // std::ranges::any_of: есть ли партия длиннее 40 минут
    const bool hasMarathon = std::ranges::any_of(records, [](const MatchRecord& r) {
        return r.durationMinutes > 40;
    });
    std::cout << "any_of (duration > 40 min): " << hasMarathon << "\n";

    // std::views::filter + std::views::transform (ленивое представление без копирования)
    auto longPlayerNames = records
        | std::views::filter([](const MatchRecord& r) { return r.durationMinutes >= 25; })
        | std::views::transform([](const MatchRecord& r) { return r.player; });
    printContainer("views::filter(>=25m) | views::transform(player)", longPlayerNames);

    // std::ranges::transform + std::span: расчёт очков и сумма для vector, среза и array
    std::vector<TournamentPoints> scoredPoints;
    std::ranges::transform(records, std::back_inserter(scoredPoints), [](const MatchRecord& r) {
        return AwardFor(AwardIndex::eWin) * r.wins + AwardFor(AwardIndex::eDraw) * r.draws;
    });
    printContainer("transform -> scoredPoints", scoredPoints);
    printContainer("std::array OUTCOME_AWARDS", OUTCOME_AWARDS);
    std::cout << "SumPoints(vector):         " << SumPoints(scoredPoints) << "\n";
    std::cout << "SumPoints(span.first(2)):  " << SumPoints(std::span{ scoredPoints }.first(2)) << "\n";
    std::cout << "SumPoints(std::array):     " << SumPoints(OUTCOME_AWARDS) << "\n";

    std::cout << "\n=== 3. std::variant + std::visit (MatchResolution) ===\n";
    std::vector<MatchResolution> resolutions{
        NormalWin{ "Alice", 38, TournamentPoints{ 1, 0 } },
        AgreedDraw{ 27, TournamentPoints{ 0, 1 } },
        TechnicalForfeit{ "Dave", "no-show after 15 min" }
    };

    for (const MatchResolution& res : resolutions)
    {
        std::visit(Overloaded{
            [](const NormalWin& w) {
                std::cout << "  [NormalWin] winner=" << w.winner << ", moves=" << w.moves
                          << ", award=" << w.award << "\n";
            },
            [](const AgreedDraw& d) {
                std::cout << "  [AgreedDraw] moves=" << d.moves << ", award=" << d.award << "\n";
            },
            [](const TechnicalForfeit& f) {
                std::cout << "  [TechnicalForfeit] absent=" << f.absentPlayer
                          << ", reason='" << f.reason << "'\n";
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
    std::cout << "Total awarded via generic lambda + std::visit: " << totalAwarded << "\n";

    std::cout << "\n=== 4. Lambda captures: [byValue], [&byRef], and [this] ===\n";
    int minWins = 1;
    auto byValue = [minWins](const MatchRecord& r) { return r.wins >= minWins; };
    auto byRef   = [&minWins](const MatchRecord& r) { return r.wins >= minWins; };
    minWins = 3; // меняем переменную ПОСЛЕ создания лямбд

    std::cout << "After changing minWins 1 -> 3:\n";
    std::cout << "  count_if with [minWins]  (captured 1): " << std::ranges::count_if(records, byValue) << "\n";
    std::cout << "  count_if with [&minWins] (sees 3):     " << std::ranges::count_if(records, byRef) << "\n";

    TournamentJournal journal{ 25, records };
    std::cout << "  TournamentJournal::CountLongGames() [this] (>= " << journal.GetThreshold()
              << " min): " << journal.CountLongGames() << "\n";

    std::cout << "\n=== 5. std::function in field: changing behavior with lambdas ===\n";
    LambdaScorer scorer{ [](const MatchRecord& r) {
        return TournamentPoints{ 1, 0 } * r.wins + TournamentPoints{ 0, 1 } * r.draws;
    } };
    std::cout << "Classic lambda for Alice (3W, 1D): " << scorer.Evaluate(records[0]) << "\n";

    // Заменяем поведение другой лямбдой (система Бильбао: 3 за победу, 1 за ничью)
    scorer.SetFormula([](const MatchRecord& r) {
        return TournamentPoints{ 3, 0 } * r.wins + TournamentPoints{ 1, 0 } * r.draws;
    });
    std::cout << "Bilbao lambda  for Alice (3W, 1D): " << scorer.Evaluate(records[0]) << "\n";

    std::cout << "\n=== End of main ===\n";
    return 0;
}
