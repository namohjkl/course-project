package tournament;

import java.util.Arrays;

public class Main {

    // Работа через интерфейс TimedGame: метод не знает конкретных классов игр.
    private static void runTimedRound(TimedGame timedGame, String roundLabel) {
        System.out.println("  clock spec: " + timedGame.getClockSpec());
        timedGame.startClock(roundLabel);
        System.out.println("  running=" + timedGame.isClockRunning());
        timedGame.stopClock();
    }

    // Проверка типа во время выполнения (instanceof):
    private static void tryLaunchWithClock(BaseGame game, String roundLabel) {
        if (game instanceof TimedGame timed) {
            System.out.println("[timed] " + game.getTitle() + " implements TimedGame:");
            runTimedRound(timed, roundLabel);
        } else {
            System.out.println("[no-clock] " + game.getTitle()
                    + " does NOT implement TimedGame (played without clock)");
        }
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Interface TimedGame & multiple inheritance (extends BaseGame implements TimedGame) ===");
        ChessGame chess = new ChessGame("Club Rapid", new Ruleset("FIDE-2026", 15), "15+10", true);
        CheckersGame checkers = new CheckersGame(
                "Russian Checkers", new Ruleset("IDF-64", 10), "Russian", 8, true);

        System.out.println("Calling runTimedRound(TimedGame) for two different classes:");
        runTimedRound(chess, "Round 1");
        runTimedRound(checkers, "Round 1");

        System.out.println("\n=== 2. Early binding (static) vs Late binding (virtual instance method) ===");
        BaseGame baseRef = new ChessGame("Blitz Cup", new Ruleset("FIDE-BLITZ", 5), "5+3", true);
        System.out.println("ChessGame.categoryLabel():          " + ChessGame.categoryLabel());
        System.out.println("BaseGame.categoryLabel() (EARLY):   " + BaseGame.categoryLabel());
        System.out.println("baseRef.describe()       (LATE):    " + baseRef.describe());

        System.out.println("\n=== 3. Runtime type check (instanceof) & standard interface Comparable<BaseGame> ===");
        BaseGame[] schedule = new BaseGame[] {
            new CheckersGame("Russian Checkers", new Ruleset("IDF-64", 15), "Russian", 8, true),
            new ExhibitionGame("Friendly Simul", new Ruleset("SIMUL-OPEN", 60), "GM Ivanov", 8),
            new ChessGame("Classic Chess", new Ruleset("FIDE-90", 90), "90+30", true)
        };

        for (BaseGame game : schedule) {
            tryLaunchWithClock(game, "Final");
        }

        Arrays.sort(schedule);
        System.out.println("Sorted by title via Comparable<BaseGame>:");
        for (BaseGame game : schedule) {
            System.out.println("  - " + game.getTitle() + " (#" + game.getGameId() + ")");
        }

        System.out.println("\n=== 4. Object configuration: static & dynamic (ScoringPolicy) ===");
        Player alice = new Player("Alice");
        Player bob = new Player("Bob");

        Match m1 = new Match(alice, bob);
        m1.start();
        m1.finish(Result.Outcome.FIRST_WIN);

        Match m2 = new Match(alice, bob);
        m2.start();
        m2.finish(Result.Outcome.FIRST_WIN);

        Match m3 = new Match(alice, bob);
        m3.start();
        m3.finish(Result.Outcome.DRAW);

        TournamentScorer scorer = new TournamentScorer("Autumn Open", new ClassicScoringPolicy());
        System.out.println("Policy: " + scorer.getPolicyName()
                + " -> Alice=" + scorer.calculatePoints(alice)
                + ", Bob=" + scorer.calculatePoints(bob));

        scorer.setPolicy(new BilbaoScoringPolicy());
        System.out.println("Policy: " + scorer.getPolicyName()
                + " -> Alice=" + scorer.calculatePoints(alice)
                + ", Bob=" + scorer.calculatePoints(bob));

        scorer.setPolicy(new KnockoutScoringPolicy());
        System.out.println("Policy: " + scorer.getPolicyName()
                + " -> Alice=" + scorer.calculatePoints(alice)
                + ", Bob=" + scorer.calculatePoints(bob));

        System.out.println("\n=== 5. Exceptions: try / catch (specific -> general) / finally ===");
        int attempts = 0;

        // 5a. Успешная операция + finally
        try {
            Match okMatch = new Match(alice, bob);
            okMatch.start();
            okMatch.finish(Result.Outcome.SECOND_WIN);
            System.out.println("Result recorded successfully: " + okMatch);
        } catch (MatchStateException e) {
            System.out.println("[caught MatchStateException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[caught TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Attempt #" + attempts + " finished (success path)");
        }

        // 5b. Попытка завершить незапущенный матч + finally
        try {
            Match planned = new Match(alice, bob);
            System.out.println("Trying to finish a PLANNED match...");
            planned.finish(Result.Outcome.FIRST_WIN);
        } catch (MatchStateException e) {
            System.out.println("[caught MatchStateException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[caught TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Attempt #" + attempts + " finished (exception path)");
        }

        // 5c. Некорректный участник (игра против самого себя) + finally
        try {
            System.out.println("Trying to create match Alice vs Alice...");
            new Match(alice, alice);
        } catch (InvalidParticipantException e) {
            System.out.println("[caught InvalidParticipantException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[caught TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Attempt #" + attempts + " finished (exception path)");
        }

        System.out.println("\n=== End of main ===");
    }
}
