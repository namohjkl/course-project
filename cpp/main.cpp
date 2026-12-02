#include "base_game.hpp"
#include "checkers_game.hpp"
#include "chess_game.hpp"
#include "match.hpp"
#include "player.hpp"
#include "ruleset.hpp"
#include "tournament_catalog.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

int main()
{
    using tournament::BaseGame;
    using tournament::CheckersGame;
    using tournament::ChessGame;
    using tournament::Match;
    using tournament::Player;
    using tournament::Result;
    using tournament::Ruleset;
    using tournament::TournamentCatalog;

    std::cout << "=== 1. Порядок конструкторов и деструкторов (база -> наследник, ~наследник -> ~база) ===\n";
    {
        auto fideRules = std::make_shared<Ruleset>("FIDE-2026", 15);
        ChessGame blitz{ "Клубный рапид", fideRules, "15+10", true };
        std::cout << "Описание: " << blitz.Describe() << "\n";

        ChessGame defaultChess;
        ChessGame movedChess = std::move(defaultChess);
        std::cout << "После перемещения: " << movedChess.Describe() << "\n";
        std::cout << "-- выход из блока --\n";
    }

    std::cout << "\n=== 2. Виртуальный деструктор через unique_ptr<BaseGame> ===\n";
    {
        auto rules = std::make_shared<Ruleset>("FIDE-BLITZ", 5);
        std::unique_ptr<BaseGame> polyGame =
            std::make_unique<ChessGame>("Вечерний блиц", rules, "5+3", true);
        std::cout << "Через BaseGame*: " << polyGame->Describe() << "\n";
        std::cout << "Сброс unique_ptr<BaseGame>:\n";
        polyGame.reset();
    }

    std::cout << "\n=== 3. Поверхностная копия против глубокой копии и Clone() ===\n";
    {
        auto sharedRules = std::make_shared<Ruleset>("OPEN-2026", 10);
        ChessGame original{ "Осенний опен", sharedRules, "10+5", true };

        ChessGame shallow = original.ShallowCopy();
        shallow.UpdateRuleset("OPEN-CHANGED", 3);
        std::cout << "После изменения регламента через поверхностную копию:\n";
        std::cout << "  оригинал: " << original.Describe() << "\n";
        std::cout << "  поверхн.: " << shallow.Describe() << "\n";

        ChessGame deepCopy{ original };
        deepCopy.UpdateRuleset("DEEP-PRIVATE", 30);
        std::cout << "После изменения регламента через глубокую копию:\n";
        std::cout << "  оригинал: " << original.Describe() << "\n";
        std::cout << "  глубокая: " << deepCopy.Describe() << "\n";

        const BaseGame& baseRef = original;
        std::unique_ptr<BaseGame> cloned = baseRef.Clone();
        cloned->UpdateRuleset("CLONED-90", 90);
        std::cout << "После изменения регламента через Clone():\n";
        std::cout << "  оригинал: " << original.Describe() << "\n";
        std::cout << "  клон:     " << cloned->Describe() << "\n";
    }

    std::cout << "\n=== 4. Переопределение (с вызовом BaseGame::Describe и без) и final ===\n";
    {
        auto chessRules = std::make_shared<Ruleset>("FIDE-CLASSIC", 60);
        auto checkersRules = std::make_shared<Ruleset>("IDF-100", 20);

        ChessGame chess{ "Большие шахматы", chessRules, "60+30", true };
        CheckersGame checkers{ "Международные шашки", checkersRules, "Международные", 10, true };

        std::cout << "ChessGame (вызывает BaseGame::Describe): " << chess.Describe() << "\n";
        std::cout << "CheckersGame (final, полная замена):     " << checkers.Describe() << "\n";
    }

    std::cout << "\n=== 5. Операции со строками std::string (конкатенация, find, substr, сравнение) ===\n";
    {
        std::string gameName = "Шахматы";
        std::string mode = "Рапид 15+10";
        std::string fullTag = gameName + ": " + mode;
        fullTag += " [FIDE]";

        const std::size_t colonPos = fullTag.find(":");
        std::string extractedName =
            (colonPos != std::string::npos) ? fullTag.substr(0, colonPos) : fullTag;

        const std::size_t bracketPos = fullTag.find("[");
        std::string extractedRules =
            (bracketPos != std::string::npos) ? fullTag.substr(bracketPos) : "";

        std::cout << "полный тег:      " << fullTag << "\n";
        std::cout << "название игры:   " << extractedName << "\n";
        std::cout << "регламент:       " << extractedRules << "\n";
        std::cout << "равно 'Шахматы': " << (extractedName == "Шахматы" ? "да" : "нет") << "\n";
    }

    std::cout << "\n=== 6. this: самоприсваивание, возврат *this, передача *this ===\n";
    {
        auto rules = std::make_shared<Ruleset>("CLUB-1", 15);
        ChessGame game{ "Кубок города", rules, "15+10", true };

        game.SetTimeControl("10+0").SetTimeControl("3+2");
        ChessGame& sameRef = game;
        game = sameRef;

        TournamentCatalog catalog{ "Весенний сезон 2026" };
        game.RegisterIn(catalog);
    }

    std::cout << "\n=== 7. Статические члены и массив указателей unique_ptr<BaseGame>[] ===\n";
    {
        TournamentCatalog catalog{ "Главный фестиваль" };

        std::unique_ptr<BaseGame> games[3];
        games[0] = std::make_unique<ChessGame>(
            "Классические шахматы", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true);
        games[1] = std::make_unique<CheckersGame>(
            "Русские шашки", std::make_shared<Ruleset>("IDF-64", 15), "Русские", 8, true);
        games[2] = std::make_unique<CheckersGame>(
            "Международные шашки", std::make_shared<Ruleset>("IDF-100", 20), "Международные", 10, true);

        for (const auto& g : games)
        {
            std::cout << "  доска=" << g->GetBoardSize() << "x" << g->GetBoardSize()
                      << ", ничья=" << g->GetDrawPoints() << " | " << g->Describe() << "\n";
            g->RegisterIn(catalog);
        }

        std::cout << "Всего создано игр (статический счётчик): "
                  << BaseGame::GetCreatedCount() << "\n";
        catalog.PrintAll();

        auto alisa = std::make_shared<Player>("Алиса");
        auto boris = std::make_shared<Player>("Борис");
        Match round1{ alisa, boris };
        round1.Start();
        round1.Finish(Result::Outcome::eFirstWin);
        alisa->PrintBrief();
        boris->PrintBrief();
    }

    std::cout << "\n=== Завершение main ===\n";
    return 0;
}
