package tournament;

import java.util.Arrays;

public class Main {

    private static void runTimedRound(TimedGame timedGame, String roundLabel) {
        System.out.println("  часы: " + timedGame.getClockSpec());
        timedGame.startClock(roundLabel);
        System.out.println("  идут=" + (timedGame.isClockRunning() ? "да" : "нет"));
        timedGame.stopClock();
    }

    private static void tryLaunchWithClock(BaseGame game, String roundLabel) {
        if (game instanceof TimedGame timed) {
            System.out.println("[с часами] «" + game.getTitle() + "» реализует TimedGame:");
            runTimedRound(timed, roundLabel);
        } else {
            System.out.println("[без часов] «" + game.getTitle()
                    + "» НЕ реализует TimedGame (проводится без часов)");
        }
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Интерфейс TimedGame и множественное наследование (BaseGame + TimedGame) ===");
        ChessGame chess = new ChessGame("Клубный рапид", new Ruleset("FIDE-2026", 15), "15+10", true);
        CheckersGame checkers = new CheckersGame(
                "Русские шашки", new Ruleset("IDF-64", 10), "Русские", 8, true);

        System.out.println("Вызов runTimedRound(TimedGame) для двух разных классов:");
        runTimedRound(chess, "Тур 1");
        runTimedRound(checkers, "Тур 1");

        System.out.println("\n=== 2. Раннее связывание (static) и позднее связывание (виртуальный метод) ===");
        BaseGame baseRef = new ChessGame("Блиц-кубок", new Ruleset("FIDE-BLITZ", 5), "5+3", true);
        System.out.println("ChessGame.categoryLabel():          " + ChessGame.categoryLabel());
        System.out.println("BaseGame.categoryLabel() (РАННЕЕ):  " + BaseGame.categoryLabel());
        System.out.println("baseRef.describe()       (ПОЗДНЕЕ): " + baseRef.describe());

        System.out.println("\n=== 3. Проверка типа (instanceof) и стандартный интерфейс Comparable<BaseGame> ===");
        BaseGame[] schedule = new BaseGame[] {
            new CheckersGame("Русские шашки", new Ruleset("IDF-64", 15), "Русские", 8, true),
            new ExhibitionGame("Дружеский сеанс", new Ruleset("SIMUL-OPEN", 60), "ГМ Иванов", 8),
            new ChessGame("Классические шахматы", new Ruleset("FIDE-90", 90), "90+30", true)
        };

        for (BaseGame game : schedule) {
            tryLaunchWithClock(game, "Финал");
        }

        Arrays.sort(schedule);
        System.out.println("Отсортировано по названию через Comparable<BaseGame>:");
        for (BaseGame game : schedule) {
            System.out.println("  - " + game.getTitle() + " (#" + game.getGameId() + ")");
        }

        System.out.println("\n=== 4. Конфигурирование объекта: статическое и динамическое (ScoringPolicy) ===");
        Player alisa = new Player("Алиса");
        Player boris = new Player("Борис");

        Match m1 = new Match(alisa, boris);
        m1.start();
        m1.finish(Result.Outcome.FIRST_WIN);

        Match m2 = new Match(alisa, boris);
        m2.start();
        m2.finish(Result.Outcome.FIRST_WIN);

        Match m3 = new Match(alisa, boris);
        m3.start();
        m3.finish(Result.Outcome.DRAW);

        TournamentScorer scorer = new TournamentScorer("Осенний опен", new ClassicScoringPolicy());
        System.out.println("Политика: " + scorer.getPolicyName()
                + " -> Алиса=" + scorer.calculatePoints(alisa)
                + ", Борис=" + scorer.calculatePoints(boris));

        scorer.setPolicy(new BilbaoScoringPolicy());
        System.out.println("Политика: " + scorer.getPolicyName()
                + " -> Алиса=" + scorer.calculatePoints(alisa)
                + ", Борис=" + scorer.calculatePoints(boris));

        scorer.setPolicy(new KnockoutScoringPolicy());
        System.out.println("Политика: " + scorer.getPolicyName()
                + " -> Алиса=" + scorer.calculatePoints(alisa)
                + ", Борис=" + scorer.calculatePoints(boris));

        System.out.println("\n=== 5. Исключения: try / catch (от частного к общему) / finally ===");
        int attempts = 0;

        try {
            Match okMatch = new Match(alisa, boris);
            okMatch.start();
            okMatch.finish(Result.Outcome.SECOND_WIN);
            System.out.println("Результат успешно зафиксирован: " + okMatch);
        } catch (MatchStateException e) {
            System.out.println("[перехвачено MatchStateException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[перехвачено TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Попытка #" + attempts + " завершена (успех)");
        }

        try {
            Match planned = new Match(alisa, boris);
            System.out.println("Попытка завершить незапущенный матч...");
            planned.finish(Result.Outcome.FIRST_WIN);
        } catch (MatchStateException e) {
            System.out.println("[перехвачено MatchStateException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[перехвачено TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Попытка #" + attempts + " завершена (исключение)");
        }

        try {
            System.out.println("Попытка создать матч Алиса против Алисы...");
            new Match(alisa, alisa);
        } catch (InvalidParticipantException e) {
            System.out.println("[перехвачено InvalidParticipantException] " + e.getMessage());
        } catch (TournamentException e) {
            System.out.println("[перехвачено TournamentException] " + e.getMessage());
        } finally {
            attempts++;
            System.out.println("[finally] Попытка #" + attempts + " завершена (исключение)");
        }

        System.out.println("\n=== Завершение main ===");
    }
}
