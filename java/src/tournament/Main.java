package tournament;

import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Method overloading: GameFinder.find(title) vs GameFinder.find(id) ===");
        List<BaseGame> schedule = List.of(
                new ChessGame("Club Rapid", new Ruleset("FIDE-2026", 15), "15+10", true),
                new CheckersGame("Russian Checkers", new Ruleset("IDF-64", 10), "Russian", 8, true),
                new ExhibitionGame("Friendly Simul", new Ruleset("SIMUL", 60), "GM Ivanov", 8)
        );

        int targetId = schedule.get(1).getGameId();
        BaseGame byTitle = GameFinder.find(schedule, "Club Rapid");
        BaseGame byId = GameFinder.find(schedule, targetId);
        BaseGame missing = GameFinder.find(schedule, 999);

        System.out.println("GameFinder.find(schedule, \"Club Rapid\"): " + byTitle);
        System.out.println("GameFinder.find(schedule, " + targetId + "):          " + byId);
        System.out.println("GameFinder.find(schedule, 999) found:    " + (missing != null));

        System.out.println("\n=== 2. Value type record TournamentPoints (plus, times, compareTo, package-private) ===");
        TournamentPoints win = TournamentPoints.of(1);
        TournamentPoints draw = TournamentPoints.of(0, 1);

        TournamentPoints alicePts = win.times(2).plus(draw);
        TournamentPoints bobPts = draw.times(3).plus(win);
        TournamentPoints bonus = draw.times(3);

        System.out.println("alicePts = " + alicePts + ", bobPts = " + bobPts + ", bonus = " + bonus);
        System.out.println("alicePts.equals(bobPts):           " + alicePts.equals(bobPts));
        System.out.println("bonus.compareTo(alicePts) < 0:     " + (bonus.compareTo(alicePts) < 0));
        System.out.println(TournamentAudit.inspectPoints("Alice", alicePts));

        System.out.println("\n=== 3. Generic method <T extends Number>: TournamentMath.winRatePercent ===");
        System.out.println("winRatePercent(Integer 3, 4):      " + TournamentMath.winRatePercent(3, 4) + "%");
        System.out.println("winRatePercent(Double 2.5, 4.0):   " + TournamentMath.winRatePercent(2.5, 4.0) + "%");
        System.out.println("winRatePercent(alicePts, 4.0):     "
                + TournamentMath.winRatePercent(alicePts.toDouble(), 4.0) + "%");
        // Не скомпилируется из-за ограничения <T extends Number>:
        // TournamentMath.winRatePercent("3", "4");

        System.out.println("\n=== 4. Generic class TimedArena<T extends TimedGame> & generic method takeAll<U> ===");
        TimedArena<ChessGame> chessHall = new TimedArena<>("Chess Hall");
        chessHall.add(new ChessGame("Blitz Final", new Ruleset("FIDE-5", 5), "5+3", true));
        chessHall.add(new ChessGame("Rapid Open", new Ruleset("FIDE-15", 15), "15+10", true));
        chessHall.get(0).startClock("Round 1");

        System.out.println(chessHall.getName() + ": size=" + chessHall.size()
                + ", running=" + chessHall.countRunningClocks()
                + ", game[1] control=" + chessHall.get(1).getTimeControl());

        TimedArena<CheckersGame> checkersHall = new TimedArena<>("Checkers Hall");
        checkersHall.add(new CheckersGame("Russian Cup", new Ruleset("IDF-64", 10), "Russian", 8, true));
        System.out.println(checkersHall.getName() + ": size=" + checkersHall.size()
                + ", game[0] variant=" + checkersHall.get(0).getVariant());

        // Стирание типов (type erasure) в Java: один и тот же класс во время выполнения
        System.out.println("Type erasure (chessHall.getClass() == checkersHall.getClass()): "
                + (chessHall.getClass() == checkersHall.getClass()));

        TimedArena<TimedGame> mainArena = new TimedArena<>("Main Timed Arena");
        mainArena.takeAll(chessHall);    // U = ChessGame
        mainArena.takeAll(checkersHall); // U = CheckersGame

        System.out.println(mainArena.getName() + ": size=" + mainArena.size()
                + ", running=" + mainArena.countRunningClocks()
                + " (chessHall=" + chessHall.size()
                + ", checkersHall=" + checkersHall.size() + ")");
        for (int i = 0; i < mainArena.size(); i++) {
            TimedGame g = mainArena.get(i);
            System.out.println("  [" + i + "] " + g.getClockSpec() + ", running=" + g.isClockRunning());
        }

        // Не скомпилируется (ExhibitionGame не реализует TimedGame):
        // TimedArena<ExhibitionGame> invalidArena = new TimedArena<>("No Clock");

        System.out.println("\n=== End of main ===");
    }
}
