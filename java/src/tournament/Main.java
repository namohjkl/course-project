package tournament;

import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Перегрузка методов: GameFinder.find(название) и GameFinder.find(id) ===");
        List<BaseGame> schedule = List.of(
                new ChessGame("Клубный рапид", new Ruleset("FIDE-2026", 15), "15+10", true),
                new CheckersGame("Русские шашки", new Ruleset("IDF-64", 10), "Русские", 8, true),
                new ExhibitionGame("Дружеский сеанс", new Ruleset("SIMUL", 60), "ГМ Иванов", 8)
        );

        int targetId = schedule.get(1).getGameId();
        BaseGame byTitle = GameFinder.find(schedule, "Клубный рапид");
        BaseGame byId = GameFinder.find(schedule, targetId);
        BaseGame missing = GameFinder.find(schedule, 999);

        System.out.println("GameFinder.find(по названию «Клубный рапид»): " + byTitle);
        System.out.println("GameFinder.find(по номеру " + targetId + "):                 " + byId);
        System.out.println("GameFinder.find(по номеру 999) найдено:       " + (missing != null));

        System.out.println("\n=== 2. Тип-значение record TournamentPoints (plus, times, compareTo, доступ в пакете) ===");
        TournamentPoints win = TournamentPoints.of(1);
        TournamentPoints draw = TournamentPoints.of(0, 1);

        TournamentPoints alisaPts = win.times(2).plus(draw);
        TournamentPoints borisPts = draw.times(3).plus(win);
        TournamentPoints bonus = draw.times(3);

        System.out.println("alisaPts = " + alisaPts + ", borisPts = " + borisPts + ", bonus = " + bonus);
        System.out.println("alisaPts.equals(borisPts):         " + alisaPts.equals(borisPts));
        System.out.println("bonus.compareTo(alisaPts) < 0:     " + (bonus.compareTo(alisaPts) < 0));
        System.out.println(TournamentAudit.inspectPoints("Алиса", alisaPts));

        System.out.println("\n=== 3. Обобщённый метод <T extends Number>: TournamentMath.winRatePercent ===");
        System.out.println("winRatePercent(Integer 3, 4):      " + TournamentMath.winRatePercent(3, 4) + "%");
        System.out.println("winRatePercent(Double 2.5, 4.0):   " + TournamentMath.winRatePercent(2.5, 4.0) + "%");
        System.out.println("winRatePercent(alisaPts, 4.0):     "
                + TournamentMath.winRatePercent(alisaPts.toDouble(), 4.0) + "%");
        // Не скомпилируется из-за ограничения <T extends Number>:
        // TournamentMath.winRatePercent("3", "4");

        System.out.println("\n=== 4. Обобщённый класс TimedArena<T extends TimedGame> и метод takeAll<U> ===");
        TimedArena<ChessGame> chessHall = new TimedArena<>("Шахматный зал");
        chessHall.add(new ChessGame("Блиц-финал", new Ruleset("FIDE-5", 5), "5+3", true));
        chessHall.add(new ChessGame("Рапид-опен", new Ruleset("FIDE-15", 15), "15+10", true));
        chessHall.get(0).startClock("Тур 1");

        System.out.println(chessHall.getName() + ": игр=" + chessHall.size()
                + ", идут часы=" + chessHall.countRunningClocks()
                + ", контроль игры[1]=" + chessHall.get(1).getTimeControl());

        TimedArena<CheckersGame> checkersHall = new TimedArena<>("Шашечный зал");
        checkersHall.add(new CheckersGame("Кубок России", new Ruleset("IDF-64", 10), "Русские", 8, true));
        System.out.println(checkersHall.getName() + ": игр=" + checkersHall.size()
                + ", вариант игры[0]=" + checkersHall.get(0).getVariant());

        // Стирание типов (type erasure) в Java: один и тот же класс во время выполнения
        System.out.println("Стирание типов (chessHall.getClass() == checkersHall.getClass()): "
                + (chessHall.getClass() == checkersHall.getClass()));

        TimedArena<TimedGame> mainArena = new TimedArena<>("Главная арена с часами");
        mainArena.takeAll(chessHall);    // U = ChessGame
        mainArena.takeAll(checkersHall); // U = CheckersGame

        System.out.println(mainArena.getName() + ": игр=" + mainArena.size()
                + ", идут часы=" + mainArena.countRunningClocks()
                + " (шахматный зал=" + chessHall.size()
                + ", шашечный зал=" + checkersHall.size() + ")");
        for (int i = 0; i < mainArena.size(); i++) {
            TimedGame g = mainArena.get(i);
            System.out.println("  [" + i + "] " + g.getClockSpec() + ", идут=" + g.isClockRunning());
        }

        // Не скомпилируется (ExhibitionGame не реализует TimedGame):
        // TimedArena<ExhibitionGame> invalidArena = new TimedArena<>("Без часов");

        System.out.println("\n=== Завершение main ===");
    }
}
