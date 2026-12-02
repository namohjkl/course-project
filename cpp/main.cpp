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

void RunTimedRound(tournament::ITimedGame& timedGame, std::string_view roundLabel)
{
    std::cout << "  часы: " << timedGame.GetClockSpec() << "\n";
    timedGame.StartClock(roundLabel);
    std::cout << "  идут=" << (timedGame.IsClockRunning() ? "да" : "нет") << "\n";
    timedGame.StopClock();
}

void TryLaunchWithClock(tournament::BaseGame& game, std::string_view roundLabel)
{
    if (auto* timed = dynamic_cast<tournament::ITimedGame*>(&game))
    {
        std::cout << "[с часами] «" << game.GetTitle() << "» реализует ITimedGame:\n";
        RunTimedRound(*timed, roundLabel);
    }
    else
    {
        std::cout << "[без часов] «" << game.GetTitle()
                  << "» НЕ реализует ITimedGame (проводится без часов)\n";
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

    std::cout << "=== 1. Интерфейс ITimedGame и множественное наследование (BaseGame + ITimedGame) ===\n";
    {
        ChessGame chess{ "Клубный рапид", std::make_shared<Ruleset>("FIDE-2026", 15), "15+10", true };
        CheckersGame checkers{
            "Русские шашки", std::make_shared<Ruleset>("IDF-64", 10), "Русские", 8, true
        };

        std::cout << "Вызов RunTimedRound(ITimedGame&) для двух разных классов:\n";
        RunTimedRound(chess, "Тур 1");
        RunTimedRound(checkers, "Тур 1");
    }

    std::cout << "\n=== 2. Раннее связывание (невиртуальный) и позднее связывание (виртуальный) ===\n";
    {
        ChessGame directChess{ "Блиц-кубок", std::make_shared<Ruleset>("FIDE-BLITZ", 5), "5+3", true };
        std::unique_ptr<BaseGame> basePtr =
            std::make_unique<ChessGame>("Блиц-кубок", std::make_shared<Ruleset>("FIDE-BLITZ", 5), "5+3", true);

        std::cout << "Прямой вызов ChessGame::GetCategory(): " << directChess.GetCategory() << "\n";
        std::cout << "Через BaseGame* GetCategory() (РАННЕЕ): " << basePtr->GetCategory() << "\n";
        std::cout << "Через BaseGame* Describe()   (ПОЗДНЕЕ): " << basePtr->Describe() << "\n";
    }

    std::cout << "\n=== 3. Проверка типа во время выполнения: dynamic_cast<ITimedGame*> ===\n";
    {
        std::unique_ptr<BaseGame> schedule[3];
        schedule[0] = std::make_unique<ChessGame>(
            "Классические шахматы", std::make_shared<Ruleset>("FIDE-90", 90), "90+30", true);
        schedule[1] = std::make_unique<CheckersGame>(
            "Международные шашки", std::make_shared<Ruleset>("IDF-100", 20), "Международные", 10, true);
        schedule[2] = std::make_unique<ExhibitionGame>(
            "Дружеский сеанс", std::make_shared<Ruleset>("SIMUL-OPEN", 60), "ГМ Иванов", 8);

        for (const auto& game : schedule)
        {
            TryLaunchWithClock(*game, "Финал");
        }
    }

    std::cout << "\n=== 4. Конфигурирование объекта: статическое и динамическое (IScoringPolicy) ===\n";
    {
        auto alisa = std::make_shared<Player>("Алиса");
        auto boris = std::make_shared<Player>("Борис");

        Match m1{ alisa, boris };
        m1.Start();
        m1.Finish(Result::Outcome::eFirstWin);

        Match m2{ alisa, boris };
        m2.Start();
        m2.Finish(Result::Outcome::eFirstWin);

        Match m3{ alisa, boris };
        m3.Start();
        m3.Finish(Result::Outcome::eDraw);

        TournamentScorer scorer{ "Осенний опен", std::make_unique<ClassicScoringPolicy>() };
        std::cout << "Политика: " << scorer.GetPolicyName()
                  << " -> Алиса=" << scorer.CalculatePoints(*alisa)
                  << ", Борис=" << scorer.CalculatePoints(*boris) << "\n";

        scorer.SetPolicy(std::make_unique<BilbaoScoringPolicy>());
        std::cout << "Политика: " << scorer.GetPolicyName()
                  << " -> Алиса=" << scorer.CalculatePoints(*alisa)
                  << ", Борис=" << scorer.CalculatePoints(*boris) << "\n";

        scorer.SetPolicy(std::make_unique<KnockoutScoringPolicy>());
        std::cout << "Политика: " << scorer.GetPolicyName()
                  << " -> Алиса=" << scorer.CalculatePoints(*alisa)
                  << ", Борис=" << scorer.CalculatePoints(*boris) << "\n";
    }

    std::cout << "\n=== 5. Исключения: try / catch (от частного к общему, по const&) / throw ===\n";
    {
        auto alisa = std::make_shared<Player>("Алиса");
        auto boris = std::make_shared<Player>("Борис");

        try
        {
            Match plannedMatch{ alisa, boris };
            plannedMatch.PrintState();
            std::cout << "Попытка завершить незапущенный матч...\n";
            plannedMatch.Finish(Result::Outcome::eFirstWin);
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[перехвачено MatchStateError] " << error.what() << "\n";
        }
        catch (const TournamentError& error)
        {
            std::cout << "[перехвачено TournamentError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[перехвачено std::exception] " << error.what() << "\n";
        }

        try
        {
            Match validMatch{ alisa, boris };
            validMatch.Start();
            validMatch.Finish(Result::Outcome::eDraw);
            validMatch.PrintState();

            std::cout << "Попытка повторно запустить завершённый матч...\n";
            validMatch.Start();
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[перехвачено MatchStateError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[перехвачено std::exception] " << error.what() << "\n";
        }

        try
        {
            std::cout << "Попытка создать матч Алиса против Алисы...\n";
            Match selfMatch{ alisa, alisa };
            selfMatch.Start();
        }
        catch (const InvalidParticipantError& error)
        {
            std::cout << "[перехвачено InvalidParticipantError] " << error.what() << "\n";
        }
        catch (const std::logic_error& error)
        {
            std::cout << "[перехвачено std::logic_error] " << error.what() << "\n";
        }

        try
        {
            auto viktor = std::make_shared<Player>("Виктор");
            Match withdrawnMatch{ viktor, boris };
            std::cout << "Виктор снимается с турнира до старта...\n";
            viktor.reset();
            withdrawnMatch.Start();
        }
        catch (const InvalidParticipantError& error)
        {
            std::cout << "[перехвачено InvalidParticipantError] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[перехвачено std::exception] " << error.what() << "\n";
        }

        try
        {
            ChessGame blitz{ "Молниеносные шахматы", std::make_shared<Ruleset>("FIDE-3", 3), "3+2", true };
            blitz.StartClock("Полуфинал");
            std::cout << "Попытка повторно запустить уже идущие часы...\n";
            blitz.StartClock("Полуфинал");
        }
        catch (const MatchStateError& error)
        {
            std::cout << "[перехвачено MatchStateError] " << error.what() << "\n";
        }
    }

    std::cout << "\n=== Завершение main ===\n";
    return 0;
}
