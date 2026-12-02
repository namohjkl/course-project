#include "base_game.hpp"
#include "checkers_game.hpp"
#include "chess_game.hpp"
#include "exhibition_game.hpp"
#include "i_scoring_policy.hpp"
#include "i_timed_game.hpp"
#include "match.hpp"
#include "player.hpp"
#include "ruleset.hpp"
#include "scoring_policies.hpp"
#include "tournament_exceptions.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace
{

// Работа через интерфейс ITimedGame: функция ничего не знает о конкретных классах игр.
void RunTimedRound(tournament::ITimedGame& timedGame, std::string_view roundLabel)
{
    std::cout << "  clock spec: " << timedGame.GetClockSpec() << "\n";
    timedGame.StartClock(roundLabel);
    std::cout << "  running=" << (timedGame.IsClockRunning() ? "true" : "false") << "\n";
    timedGame.StopClock();
}

// Проверка типа во время выполнения (dynamic_cast):
// на границе проверяем, поддерживает ли игра контракт ITimedGame.
void TryLaunchWithClock(tournament::BaseGame& game, std::string_view roundLabel)
{
    if (auto* timed = dynamic_cast<tournament::ITimedGame*>(&game))
    {
        std::cout << "[timed] " << game.GetTitle() << " implements ITimedGame:\n";
        RunTimedRound(*timed, roundLabel);
    }
    else
    {
        std::cout << "[no-clock] " << game.GetTitle()
                  << " does NOT implement ITimedGame (played without clock)\n";
    }
}

} // namespace

int main()
{
    using tournament::BaseGame;
    using tournament::BilbaoScoringPolicy;
    using tournament::CheckersGame;
    using tournament::ChessGame;
    using tournament::ClassicScoringPolicy;
    using tournament::ExhibitionGame;
    using tournament::InvalidParticipantError;
    using tournament::KnockoutScoringPolicy;
    using tournament::Match;
    using tournament::MatchStateError;
    using tournament::Player;
    using tournament::Result;
    using tournament::Ruleset;
    using tournament::TournamentError;
    using tournament::TournamentScorer;

    std::cout << "=== 1. Interface ITimedGame & multiple inheritance (BaseGame + ITimedGame) ===\n";
    {
        ChessGame chess{ "Club Rapid", std::make_shared<Ruleset>("FIDE-2026", 15), "15+10", true };
        CheckersGame checkers{
            "Russian Checkers", std::make_shared<Ruleset>("IDF-64", 10), "Russian", 8, true
        };

        std::cout << "Calling RunTimedRound(ITimedGame&) for two different classes:\n";
        RunTimedRound(chess, "Round 1");
        RunTimedRound(checkers, "Round 1");
    }

    std::cout << "\n=== 2. Early binding (non-virtual) vs Late binding (virtual) ===\n";
    {
        ChessGame directChess{ "Blitz Cup", std::make_shared<Ruleset>("FIDE-BLITZ", 5), "5+3", true };
        std::unique_ptr<BaseGame> basePtr =
            std::make_unique<ChessGame>("Blitz Cup", std::make_shared<Ruleset>("FIDE-BLITZ", 5), "5+3", true);

        std::cout << "Direct ChessGame::GetCategory():       " << directChess.GetCategory() << "\n";
        std::cout << "Via BaseGame* GetCategory() (EARLY):   " << basePtr->GetCategory() << "\n";
        std::cout << "Via BaseGame* Describe()    (LATE):    " << basePtr->Describe() << "\n";
    }

    std::cout << "\n=== 3. Runtime type check: dynamic_cast<ITimedGame*> ===\n";
    {
        std::unique_ptr<BaseGame> schedule[3];
        schedule[0] = std::make_unique<ChessGame>(
            "Classic Chess", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true);
        schedule[1] = std::make_unique<CheckersGame>(
            "International Checkers", std::make_shared<Ruleset>("IDF-100", 20), "International", 10, true);
        schedule[2] = std::make_unique<ExhibitionGame>(
            "Friendly Simul", std::make_shared<Ruleset>("SIMUL-OPEN", 60), "GM Ivanov", 8);

        for (const auto& game : schedule)
        {
            TryLaunchWithClock(*game, "Final");
        }
    }

    std::cout << "\n=== 4. Object configuration: static & dynamic (unique_ptr<IScoringPolicy>) ===\n";
    {
        auto alice = std::make_shared<Player>("Alice");
        auto bob = std::make_shared<Player>("Bob");

        // Проведём 3 матча: 2 победы Alice, 1 ничья
        Match m1{ alice, bob };
        m1.Start();
        m1.Finish(Result::Outcome::eFirstWin);

        Match m2{ alice, bob };
        m2.Start();
        m2.Finish(Result::Outcome::eFirstWin);

        Match m3{ alice, bob };
        m3.Start();
        m3.Finish(Result::Outcome::eDraw);

        // Статическое конфигурирование: задаём ClassicScoringPolicy при создании
        TournamentScorer scorer{ "Autumn Open", std::make_unique<ClassicScoringPolicy>() };
        std::cout << "Policy: " << scorer.GetPolicyName()
                  << " -> Alice=" << scorer.CalculatePoints(*alice)
                  << ", Bob=" << scorer.CalculatePoints(*bob) << "\n";

        // Динамическое конфигурирование: меняем поведение на BilbaoScoringPolicy во время работы
        scorer.SetPolicy(std::make_unique<BilbaoScoringPolicy>());
        std::cout << "Policy: " << scorer.GetPolicyName()
                  << " -> Alice=" << scorer.CalculatePoints(*alice)
                  << ", Bob=" << scorer.CalculatePoints(*bob) << "\n";

        // Динамическое конфигурирование: меняем на KnockoutScoringPolicy
        scorer.SetPolicy(std::make_unique<KnockoutScoringPolicy>());
        std::cout << "Policy: " << scorer.GetPolicyName()
                  << " -> Alice=" << scorer.CalculatePoints(*alice)
                  << ", Bob=" << scorer.CalculatePoints(*bob) << "\n";
    }

    std::cout << "\n=== 5. Exceptions: try / catch (specific -> general, by const&) / throw ===\n";
    {
        auto alice = std::make_shared<Player>("Alice");
        auto bob = std::make_shared<Player>("Bob");

        // 5a. Попытка завершить незапущенный матч -> MatchStateError
        try
        {
            Match plannedMatch{ alice, bob };
            plannedMatch.PrintState();
            std::cout << "Trying to finish a Planned match...\n";
            plannedMatch.Finish(Result::Outcome::eFirstWin);
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[caught MatchStateError] " << error.what() << "\n";
        }
        catch (const TournamentError& error)
        {
            std::cout << "[caught TournamentError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[caught std::exception] " << error.what() << "\n";
        }

        // 5b. Корректный сценарий + попытка повторно запустить завершённый матч
        try
        {
            Match validMatch{ alice, bob };
            validMatch.Start();
            validMatch.Finish(Result::Outcome::eDraw);
            validMatch.PrintState();

            std::cout << "Trying to restart a Finished match...\n";
            validMatch.Start();
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[caught MatchStateError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[caught std::exception] " << error.what() << "\n";
        }

        // 5c. Некорректные участники: игра игрока против самого себя -> InvalidParticipantError
        try
        {
            std::cout << "Trying to create match Alice vs Alice...\n";
            Match selfMatch{ alice, alice };
            selfMatch.Start();
        }
        catch (const InvalidParticipantError& error)
        {
            std::cout << "[caught InvalidParticipantError] " << error.what() << "\n";
        }
        catch (const std::logic_error& error)
        {
            std::cout << "[caught std::logic_error] " << error.what() << "\n";
        }

        // 5d. Выбывший участник (weak_ptr expired) -> InvalidParticipantError
        try
        {
            auto carol = std::make_shared<Player>("Carol");
            Match withdrawnMatch{ carol, bob };
            std::cout << "Carol withdraws before start...\n";
            carol.reset();
            withdrawnMatch.Start();
        }
        catch (const InvalidParticipantError& error)
        {
            std::cout << "[caught InvalidParticipantError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[caught std::exception] " << error.what() << "\n";
        }

        // 5e. Повторный запуск уже запущенных часов -> MatchStateError (и свёртка стека RAII)
        try
        {
            ChessGame blitz{ "Speed Chess", std::make_shared<Ruleset>("FIDE-3", 3), "3+2", true };
            blitz.StartClock("Semi-final");
            std::cout << "Trying to start already running clock...\n";
            blitz.StartClock("Semi-final");
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[caught MatchStateError] " << error.what() << "\n";
        }
    }

    std::cout << "\n=== End of main ===\n";
    return 0;
}
