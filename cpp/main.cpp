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

    std::cout << "=== 1. Перегрузка функций: FindGame(название) и FindGame(id) ===\n";
    {
        GameList schedule;
        schedule.push_back(std::make_unique<ChessGame>(
            "Клубный рапид", std::make_shared<Ruleset>("FIDE-2026", 15), "15+10", true));
        schedule.push_back(std::make_unique<CheckersGame>(
            "Русские шашки", std::make_shared<Ruleset>("IDF-64", 10), "Русские", 8, true));
        schedule.push_back(std::make_unique<ExhibitionGame>(
            "Дружеский сеанс", std::make_shared<Ruleset>("SIMUL", 60), "ГМ Иванов", 8));

        const int targetId = schedule[1]->GetGameId();
        const BaseGame* byTitle = FindGame(schedule, "Клубный рапид");
        const BaseGame* byId    = FindGame(schedule, targetId);
        const BaseGame* missing = FindGame(schedule, 999);

        std::cout << "FindGame(по названию «Клубный рапид»): ";
        if (byTitle != nullptr)
        {
            std::cout << *byTitle << "\n";
        }

        std::cout << "FindGame(по номеру " << targetId << "):                 ";
        if (byId != nullptr)
        {
            std::cout << *byId << "\n";
        }

        std::cout << "FindGame(по номеру 999) найдено:       " << (missing != nullptr) << "\n";
    }

    std::cout << "\n=== 2. Перегрузка операторов и дружественный operator<< ===\n";
    {
        const TournamentPoints win{ 1, 0 };  // 1.0 очк.
        const TournamentPoints draw{ 0, 1 }; // 0.5 очк.

        TournamentPoints alisaPts = win * 2 + draw; // 2.5 очк.
        TournamentPoints borisPts = 3 * draw;       // 1.5 очк.
        borisPts += win;                            // 2.5 очк.

        TournamentPoints bonus = draw;
        bonus *= 3; // 1.5 очк.

        std::cout << "alisaPts = " << alisaPts << ", borisPts = " << borisPts
                  << ", bonus = " << bonus << "\n";
        std::cout << "alisaPts == borisPts: " << (alisaPts == borisPts) << "\n";
        std::cout << "bonus < alisaPts:     " << (bonus < alisaPts) << "\n";
        std::cout << "alisaPts > bonus:     " << (alisaPts > bonus) << "\n";

        ChessGame c1{ "Кубок города", std::make_shared<Ruleset>("FIDE-1", 15), "15+10", true };
        ChessGame c2{ "Кубок города", std::make_shared<Ruleset>("FIDE-2", 20), "15+10", true };
        ChessGame c3{ "Кубок города", std::make_shared<Ruleset>("FIDE-1", 15), "3+2", true };
        std::cout << "c1 == c2 (совпадают название и контроль): " << (c1 == c2) << "\n";
        std::cout << "c1 != c3 (разный контроль времени):       " << (c1 != c3) << "\n";
    }

    std::cout << "\n=== 3. Потоковый вывод operator<< для иерархии BaseGame ===\n";
    {
        GameList items;
        items.push_back(std::make_unique<ChessGame>(
            "Большие шахматы", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true));
        items.push_back(std::make_unique<CheckersGame>(
            "Международные шашки", std::make_shared<Ruleset>("IDF-100", 20), "Международные", 10, true));
        items.push_back(std::make_unique<ExhibitionGame>(
            "Открытая лекция", std::make_shared<Ruleset>("OPEN", 45), "ГМ Петров", 8));

        for (const auto& item : items)
        {
            std::cout << "  " << *item << "\n";
        }
    }

    std::cout << "\n=== 4. Шаблонная функция с концептом C++20 Numeric ===\n";
    {
        std::cout << "WinRatePercent<int>(3, 4):        " << WinRatePercent(3, 4) << "%\n";
        std::cout << "WinRatePercent<double>(2.5, 4.0): " << WinRatePercent(2.5, 4.0) << "%\n";
        std::cout << "WinRatePercent<double>(alisaPts): "
                  << WinRatePercent(TournamentPoints{ 2, 1 }.ToDouble(), 4.0) << "%\n";

        // Вызов с недопустимым типом (отклоняется концептом Numeric на этапе компиляции):
        // WinRatePercent(std::string{ "3" }, std::string{ "4" });
    }

    std::cout << "\n=== 5. Шаблонный класс TimedArena<T> (концепт std::derived_from<T, ITimedGame>) ===\n";
    {
        TimedArena<ChessGame> chessHall{ "Шахматный зал" };
        chessHall.Add(std::make_unique<ChessGame>(
            "Блиц-финал", std::make_shared<Ruleset>("FIDE-5", 5), "5+3", true));
        chessHall.Add(std::make_unique<ChessGame>(
            "Рапид-опен", std::make_shared<Ruleset>("FIDE-15", 15), "15+10", true));
        chessHall[0].StartClock("Тур 1");

        std::cout << chessHall.GetName() << ": игр=" << chessHall.Size()
                  << ", идут часы=" << chessHall.CountRunningClocks()
                  << ", контроль игры[1]=" << chessHall[1].GetTimeControl() << "\n";

        TimedArena<CheckersGame> checkersHall{ "Шашечный зал" };
        checkersHall.Add(std::make_unique<CheckersGame>(
            "Кубок России", std::make_shared<Ruleset>("IDF-64", 10), "Русские", 8, true));
        std::cout << checkersHall.GetName() << ": игр=" << checkersHall.Size()
                  << ", вариант игры[0]=" << checkersHall[0].GetVariant() << "\n";

        TimedArena<ITimedGame> mainArena{ "Главная арена с часами" };
        mainArena.TakeAll(chessHall);
        mainArena.TakeAll(checkersHall);

        std::cout << mainArena.GetName() << ": игр=" << mainArena.Size()
                  << ", идут часы=" << mainArena.CountRunningClocks()
                  << " (шахматный зал=" << chessHall.Size()
                  << ", шашечный зал=" << checkersHall.Size() << ")\n";
        for (std::size_t i = 0; i < mainArena.Size(); ++i)
        {
            std::cout << "  [" << i << "] " << mainArena[i].GetClockSpec()
                      << ", идут=" << mainArena[i].IsClockRunning() << "\n";
        }

        // Недопустимый тип (ExhibitionGame не наследует ITimedGame — отклоняется концептом):
        // TimedArena<ExhibitionGame> invalidArena{ "Без часов" };
    }

    std::cout << "\n=== Завершение main ===\n";
    return 0;
}
