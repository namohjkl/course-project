#include "base_game.hpp"
#include "checkers_game.hpp"
#include "chess_game.hpp"
#include "exhibition_game.hpp"
#include "game_finder.hpp"
#include "i_timed_game.hpp"
#include "ruleset.hpp"
#include "timed_arena.hpp"
#include "tournament_math.hpp"
#include "tournament_points.hpp"

#include <iostream>
#include <memory>
#include <string>

int main()
{
    using tournament::BaseGame;
    using tournament::CheckersGame;
    using tournament::ChessGame;
    using tournament::ExhibitionGame;
    using tournament::FindGame;
    using tournament::GameList;
    using tournament::ITimedGame;
    using tournament::Ruleset;
    using tournament::TimedArena;
    using tournament::TournamentPoints;
    using tournament::WinRatePercent;

    std::cout << std::boolalpha;

    std::cout << "=== 1. Function overloading: FindGame(title) vs FindGame(id) ===\n";
    {
        GameList schedule;
        schedule.push_back(std::make_unique<ChessGame>(
            "Club Rapid", std::make_shared<Ruleset>("FIDE-2026", 15), "15+10", true));
        schedule.push_back(std::make_unique<CheckersGame>(
            "Russian Checkers", std::make_shared<Ruleset>("IDF-64", 10), "Russian", 8, true));
        schedule.push_back(std::make_unique<ExhibitionGame>(
            "Friendly Simul", std::make_shared<Ruleset>("SIMUL", 60), "GM Ivanov", 8));

        const int targetId = schedule[1]->GetGameId();
        const BaseGame* byTitle = FindGame(schedule, "Club Rapid");
        const BaseGame* byId    = FindGame(schedule, targetId);
        const BaseGame* missing = FindGame(schedule, 999);

        std::cout << "FindGame(schedule, \"Club Rapid\"): ";
        if (byTitle != nullptr)
        {
            std::cout << *byTitle << "\n";
        }

        std::cout << "FindGame(schedule, " << targetId << "):          ";
        if (byId != nullptr)
        {
            std::cout << *byId << "\n";
        }

        std::cout << "FindGame(schedule, 999) found:    " << (missing != nullptr) << "\n";
    }

    std::cout << "\n=== 2. Operator overloading & friend operator<< ===\n";
    {
        const TournamentPoints win{ 1, 0 };  // 1.0 pts
        const TournamentPoints draw{ 0, 1 }; // 0.5 pts

        TournamentPoints alicePts = win * 2 + draw; // 2.5 pts
        TournamentPoints bobPts   = 3 * draw;       // 1.5 pts (симметричный operator*)
        bobPts += win;                              // 2.5 pts (составной operator+=)

        TournamentPoints bonus = draw;
        bonus *= 3; // 1.5 pts (составной operator*=)

        std::cout << "alicePts = " << alicePts << ", bobPts = " << bobPts
                  << ", bonus = " << bonus << "\n";
        std::cout << "alicePts == bobPts: " << (alicePts == bobPts) << "\n";
        std::cout << "bonus < alicePts:   " << (bonus < alicePts) << "\n";
        std::cout << "alicePts > bonus:   " << (alicePts > bonus) << "\n";

        // Сравнение объектов иерархии (operator==; в C++20 != выводится автоматически)
        ChessGame c1{ "City Cup", std::make_shared<Ruleset>("FIDE-1", 15), "15+10", true };
        ChessGame c2{ "City Cup", std::make_shared<Ruleset>("FIDE-2", 20), "15+10", true };
        ChessGame c3{ "City Cup", std::make_shared<Ruleset>("FIDE-1", 15), "3+2", true };
        std::cout << "c1 == c2 (same title/control): " << (c1 == c2) << "\n";
        std::cout << "c1 != c3 (different control):  " << (c1 != c3) << "\n";
    }

    std::cout << "\n=== 3. Stream output operator<< for BaseGame hierarchy ===\n";
    {
        GameList items;
        items.push_back(std::make_unique<ChessGame>(
            "Grand Chess", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true));
        items.push_back(std::make_unique<CheckersGame>(
            "International Checkers", std::make_shared<Ruleset>("IDF-100", 20), "International", 10, true));
        items.push_back(std::make_unique<ExhibitionGame>(
            "Open Lecture", std::make_shared<Ruleset>("OPEN", 45), "GM Petrov", 8));

        for (const auto& item : items)
        {
            // Статический выбор operator<<(ostream&, const BaseGame&),
            // внутри которого работает динамический вызов Describe().
            std::cout << "  " << *item << "\n";
        }
    }

    std::cout << "\n=== 4. Template function with C++20 concept Numeric ===\n";
    {
        std::cout << "WinRatePercent<int>(3, 4):        " << WinRatePercent(3, 4) << "%\n";
        std::cout << "WinRatePercent<double>(2.5, 4.0): " << WinRatePercent(2.5, 4.0) << "%\n";
        std::cout << "WinRatePercent<double>(alicePts): "
                  << WinRatePercent(TournamentPoints{ 2, 1 }.ToDouble(), 4.0) << "%\n";

        // Вызов с недопустимым типом (отклоняется концептом Numeric на этапе компиляции):
        // WinRatePercent(std::string{ "3" }, std::string{ "4" });
        // WinRatePercent(TournamentPoints{ 2, 1 }, TournamentPoints{ 4, 0 });
    }

    std::cout << "\n=== 5. Template class TimedArena<T> (concept std::derived_from<T, ITimedGame>) ===\n";
    {
        // Использование шаблона с типом ChessGame
        TimedArena<ChessGame> chessHall{ "Chess Hall" };
        chessHall.Add(std::make_unique<ChessGame>(
            "Blitz Final", std::make_shared<Ruleset>("FIDE-5", 5), "5+3", true));
        chessHall.Add(std::make_unique<ChessGame>(
            "Rapid Open", std::make_shared<Ruleset>("FIDE-15", 15), "15+10", true));
        chessHall[0].StartClock("Round 1");

        // Точный тип ChessGame& без dynamic_cast — доступ к GetTimeControl() напрямую
        std::cout << chessHall.GetName() << ": size=" << chessHall.Size()
                  << ", running=" << chessHall.CountRunningClocks()
                  << ", game[1] control=" << chessHall[1].GetTimeControl() << "\n";

        // Использование шаблона со вторым типом — CheckersGame
        TimedArena<CheckersGame> checkersHall{ "Checkers Hall" };
        checkersHall.Add(std::make_unique<CheckersGame>(
            "Russian Cup", std::make_shared<Ruleset>("IDF-64", 10), "Russian", 8, true));
        std::cout << checkersHall.GetName() << ": size=" << checkersHall.Size()
                  << ", game[0] variant=" << checkersHall[0].GetVariant() << "\n";

        // Использование шаблона с интерфейсом ITimedGame и шаблонным методом TakeAll<U>
        TimedArena<ITimedGame> mainArena{ "Main Timed Arena" };
        mainArena.TakeAll(chessHall);    // U = ChessGame
        mainArena.TakeAll(checkersHall); // U = CheckersGame

        std::cout << mainArena.GetName() << ": size=" << mainArena.Size()
                  << ", running=" << mainArena.CountRunningClocks()
                  << " (chessHall=" << chessHall.Size()
                  << ", checkersHall=" << checkersHall.Size() << ")\n";
        for (std::size_t i = 0; i < mainArena.Size(); ++i)
        {
            std::cout << "  [" << i << "] " << mainArena[i].GetClockSpec()
                      << ", running=" << mainArena[i].IsClockRunning() << "\n";
        }

        // Недопустимый тип (ExhibitionGame не наследует ITimedGame — отклоняется концептом):
        // TimedArena<ExhibitionGame> invalidArena{ "No Clock" };
    }

    std::cout << "\n=== End of main ===\n";
    return 0;
}
