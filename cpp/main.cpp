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

    std::cout << "=== 1. Constructors & destructors order (base -> derived, ~derived -> ~base) ===\n";
    {
        auto fideRules = std::make_shared<Ruleset>("FIDE-2026", 15);
        ChessGame blitz{ "Club Rapid", fideRules, "15+10", true };
        std::cout << "Describe: " << blitz.Describe() << "\n";

        ChessGame defaultChess;
        ChessGame movedChess = std::move(defaultChess);
        std::cout << "Moved:    " << movedChess.Describe() << "\n";
        std::cout << "-- leaving scope --\n";
    }

    std::cout << "\n=== 2. Virtual destructor via unique_ptr<BaseGame> ===\n";
    {
        auto rules = std::make_shared<Ruleset>("FIDE-BLITZ", 5);
        std::unique_ptr<BaseGame> polyGame =
            std::make_unique<ChessGame>("Evening Blitz", rules, "5+3", true);
        std::cout << "Through BaseGame*: " << polyGame->Describe() << "\n";
        std::cout << "Resetting unique_ptr<BaseGame>:\n";
        polyGame.reset();
    }

    std::cout << "\n=== 3. Shallow copy vs Deep copy & Clone() ===\n";
    {
        auto sharedRules = std::make_shared<Ruleset>("OPEN-2026", 10);
        ChessGame original{ "Autumn Open", sharedRules, "10+5", true };

        // Поверхностная копия: делит тот же shared_ptr<Ruleset>
        ChessGame shallow = original.ShallowCopy();
        shallow.UpdateRuleset("OPEN-CHANGED", 3);
        std::cout << "After shallow copy ruleset change:\n";
        std::cout << "  original: " << original.Describe() << "\n";
        std::cout << "  shallow:  " << shallow.Describe() << "\n";

        // Глубокая копия через конструктор копирования
        ChessGame deepCopy{ original };
        deepCopy.UpdateRuleset("DEEP-PRIVATE", 30);
        std::cout << "After deep copy ruleset change:\n";
        std::cout << "  original: " << original.Describe() << "\n";
        std::cout << "  deepCopy: " << deepCopy.Describe() << "\n";

        // Полиморфное клонирование через базовый указатель
        const BaseGame& baseRef = original;
        std::unique_ptr<BaseGame> cloned = baseRef.Clone();
        cloned->UpdateRuleset("CLONED-90", 90);
        std::cout << "After Clone() ruleset change:\n";
        std::cout << "  original: " << original.Describe() << "\n";
        std::cout << "  cloned:   " << cloned->Describe() << "\n";
    }

    std::cout << "\n=== 4. Override (with/without BaseGame::Describe) & final ===\n";
    {
        auto chessRules = std::make_shared<Ruleset>("FIDE-CLASSIC", 60);
        auto checkersRules = std::make_shared<Ruleset>("IDF-100", 20);

        ChessGame chess{ "Grand Chess", chessRules, "60+30", true };
        CheckersGame checkers{ "International Checkers", checkersRules, "International", 10, true };

        std::cout << "ChessGame (calls BaseGame::Describe):     " << chess.Describe() << "\n";
        std::cout << "CheckersGame (final, replaces Describe):  " << checkers.Describe() << "\n";
    }

    std::cout << "\n=== 5. std::string operations (concat, find, substr, compare) ===\n";
    {
        std::string gameName = "Chess";
        std::string mode = "Rapid 15+10";
        std::string fullTag = gameName + ": " + mode; // конкатенация
        fullTag += " [FIDE]";

        const std::size_t colonPos = fullTag.find(":");
        std::string extractedName =
            (colonPos != std::string::npos) ? fullTag.substr(0, colonPos) : fullTag;

        const std::size_t bracketPos = fullTag.find("[");
        std::string extractedRules =
            (bracketPos != std::string::npos) ? fullTag.substr(bracketPos) : "";

        std::cout << "fullTag:        " << fullTag << "\n";
        std::cout << "extractedName:  " << extractedName << "\n";
        std::cout << "extractedRules: " << extractedRules << "\n";
        std::cout << "equals 'Chess': " << (extractedName == "Chess" ? "true" : "false") << "\n";
    }

    std::cout << "\n=== 6. this: self-assignment, returning *this, passing *this ===\n";
    {
        auto rules = std::make_shared<Ruleset>("CLUB-1", 15);
        ChessGame game{ "City Cup", rules, "15+10", true };

        // Возврат *this (цепочка) и проверка самоприсваивания
        game.SetTimeControl("10+0").SetTimeControl("3+2");
        ChessGame& sameRef = game;
        game = sameRef; // проверка if (this == &other)

        // Передача *this другому объекту (TournamentCatalog)
        TournamentCatalog catalog{ "Spring Season 2026" };
        game.RegisterIn(catalog);
    }

    std::cout << "\n=== 7. Static members & polymorphic array unique_ptr<BaseGame>[] ===\n";
    {
        TournamentCatalog catalog{ "Main Festival" };

        std::unique_ptr<BaseGame> games[3];
        games[0] = std::make_unique<ChessGame>(
            "Classic Chess", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true);
        games[1] = std::make_unique<CheckersGame>(
            "Russian Checkers", std::make_shared<Ruleset>("IDF-64", 15), "Russian", 8, true);
        games[2] = std::make_unique<CheckersGame>(
            "International Checkers", std::make_shared<Ruleset>("IDF-100", 20), "International", 10, true);

        for (const auto& g : games)
        {
            std::cout << "  board=" << g->GetBoardSize() << "x" << g->GetBoardSize()
                      << " drawPts=" << g->GetDrawPoints() << " | " << g->Describe() << "\n";
            g->RegisterIn(catalog);
        }

        std::cout << "Total BaseGame objects created (static counter): "
                  << BaseGame::GetCreatedCount() << "\n";
        catalog.PrintAll();

        // Связь с классами ЛР 3 (Player + Match)
        auto alice = std::make_shared<Player>("Alice");
        auto bob = std::make_shared<Player>("Bob");
        Match round1{ alice, bob };
        round1.Start();
        round1.Finish(Result::Outcome::eFirstWin);
        alice->PrintBrief();
        bob->PrintBrief();
    }

    std::cout << "\n=== End of main ===\n";
    return 0;
}
