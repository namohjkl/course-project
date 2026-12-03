package tournament;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.Optional;
import java.util.TreeMap;

public class Main {

    // Аналог std::array<TournamentPoints, 3>: массив фиксированной длины.
    private static final TournamentPoints[] OUTCOME_AWARDS = {
        TournamentPoints.of(1, 0), // Победа: 1.0 очк.
        TournamentPoints.of(0, 1), // Ничья:  0.5 очк.
        TournamentPoints.of(0, 0)  // Поражение: 0.0 очк.
    };

    // Замена обобщённой лямбды C++ в Java — обобщённый метод.
    private static <T> void printAll(String label, Iterable<T> items) {
        StringBuilder sb = new StringBuilder(label).append(": [");
        boolean first = true;
        for (T item : items) {
            if (!first) {
                sb.append(", ");
            }
            sb.append(item);
            first = false;
        }
        sb.append("]");
        System.out.println(sb);
    }

    private static TournamentPoints sumPoints(List<TournamentPoints> values) {
        return values.stream().reduce(TournamentPoints.of(0, 0), TournamentPoints::plus);
    }

    private static String describeResolution(MatchResolution resolution) {
        return switch (resolution) {
            case MatchResolution.NormalWin w ->
                    "  [Победа] победитель=" + w.winner() + ", ходов=" + w.moves() + ", награда=" + w.award();
            case MatchResolution.AgreedDraw d ->
                    "  [Ничья] ходов=" + d.moves() + ", награда=" + d.award();
            case MatchResolution.TechnicalForfeit f ->
                    "  [Техническое поражение] отсутствовал=" + f.absentPlayer() + ", причина=«" + f.reason() + "»";
        };
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Коллекции: ArrayList<BaseGame>, T[], LinkedList, TreeMap, subList ===");
        List<BaseGame> games = new ArrayList<>();
        games.add(new CheckersGame("Русские шашки", new Ruleset("IDF-64", 15), "Русские", 8, true));
        games.add(new ExhibitionGame("Дружеский сеанс", new Ruleset("SIMUL", 60), "ГМ Иванов", 8));
        games.add(new ChessGame("Классические шахматы", new Ruleset("FIDE-90", 90), "90+30", true));
        games.add(new CheckersGame("Международные шашки", new Ruleset("IDF-100", 20), "Международные", 10, true));

        // list.sort(Comparator) — аналог std::ranges::sort
        games.sort(Comparator.comparing(BaseGame::getTitle));
        System.out.println("Игры, отсортированные по названию (ArrayList<BaseGame>):");
        games.forEach(g -> System.out.println("  " + g));

        // stream().filter(...).findFirst() — аналог std::find_if
        Optional<BaseGame> bigBoard = games.stream()
                .filter(g -> g.getBoardSize() == 10)
                .findFirst();
        bigBoard.ifPresent(g -> System.out.println("findFirst (доска 10x10): " + g));

        // LinkedList — аналог std::list
        LinkedList<String> waitlist = new LinkedList<>(List.of("Алиса", "Борис", "Виктор", "Глеб", "Дарья"));
        System.out.println("LinkedList содержит «Виктор» (индекс=" + waitlist.indexOf("Виктор") + "): "
                + waitlist.contains("Виктор"));
        waitlist.remove("Глеб");
        printAll("очередь после remove «Глеб»", waitlist);

        // TreeMap — аналог std::map (отсортирован по ключам)
        TreeMap<String, TournamentPoints> standings = new TreeMap<>();
        standings.put("Виктор", TournamentPoints.of(1, 1));
        standings.put("Алиса", TournamentPoints.of(2, 1));
        standings.merge("Борис", OUTCOME_AWARDS[0], TournamentPoints::plus);
        standings.merge("Борис", OUTCOME_AWARDS[1], TournamentPoints::plus);
        System.out.println("Турнирная таблица TreeMap (по алфавиту):");
        for (Map.Entry<String, TournamentPoints> entry : standings.entrySet()) {
            System.out.println("  " + entry.getKey() + ": " + entry.getValue());
        }

        System.out.println("\n=== 2. Алгоритмы Stream API и Collections ===");
        List<MatchRecord> records = new ArrayList<>(List.of(
                new MatchRecord("Алиса", "Классические шахматы", 3, 1, 45, false),
                new MatchRecord("Борис", "Русские шашки", 2, 1, 22, false),
                new MatchRecord("Виктор", "Международные шашки", 1, 2, 31, false),
                new MatchRecord("Глеб", "Классические шахматы", 0, 0, 12, true),
                new MatchRecord("Дарья", "Русские шашки", 2, 0, 18, false)
        ));

        // copy — new ArrayList<>(records)
        List<MatchRecord> archive = new ArrayList<>(records);
        System.out.println("архив скопирован (new ArrayList): записей=" + archive.size());

        // remove_if — removeIf
        records.removeIf(MatchRecord::disqualified);
        System.out.println("записи после removeIf дисквалифицированных: записей=" + records.size());

        // min_element / max_element — Collections.min / Collections.max
        Comparator<MatchRecord> byDuration = Comparator.comparingInt(MatchRecord::durationMinutes);
        MatchRecord shortest = Collections.min(records, byDuration);
        MatchRecord longest = Collections.max(records, byDuration);
        System.out.println("Collections.min (самая короткая партия): " + shortest.player()
                + " (" + shortest.durationMinutes() + " мин)");
        System.out.println("Collections.max (самая длинная партия):  " + longest.player()
                + " (" + longest.durationMinutes() + " мин)");

        // copy_if — stream().filter(...).toList()
        List<MatchRecord> leaders = records.stream()
                .filter(r -> r.wins() >= 2)
                .toList();
        System.out.println("filter(побед >= 2).toList(): найдено=" + leaders.size());

        // any_of — anyMatch
        boolean hasMarathon = records.stream().anyMatch(r -> r.durationMinutes() > 40);
        System.out.println("anyMatch (длительность > 40 мин): " + hasMarathon);

        // views::filter | views::transform — stream().filter().map()
        List<String> longPlayerNames = records.stream()
                .filter(r -> r.durationMinutes() >= 25)
                .map(MatchRecord::player)
                .toList();
        printAll("stream().filter(>=25 мин).map(игрок)", longPlayerNames);

        // transform + subList (аналог std::span)
        List<TournamentPoints> scoredPoints = records.stream()
                .map(r -> OUTCOME_AWARDS[0].times(r.wins()).plus(OUTCOME_AWARDS[1].times(r.draws())))
                .toList();
        printAll("map -> начисленные очки", scoredPoints);
        printAll("T[] OUTCOME_AWARDS", Arrays.asList(OUTCOME_AWARDS));
        System.out.println("sumPoints(list):         " + sumPoints(scoredPoints));
        System.out.println("sumPoints(subList(0,2)): " + sumPoints(scoredPoints.subList(0, 2)));
        System.out.println("sumPoints(array):        " + sumPoints(Arrays.asList(OUTCOME_AWARDS)));

        System.out.println("\n=== 3. sealed interface + record + switch (аналог std::variant) ===");
        List<MatchResolution> resolutions = List.of(
                new MatchResolution.NormalWin("Алиса", 38, TournamentPoints.of(1, 0)),
                new MatchResolution.AgreedDraw(27, TournamentPoints.of(0, 1)),
                new MatchResolution.TechnicalForfeit("Глеб", "неявка через 15 мин")
        );
        resolutions.forEach(res -> System.out.println(describeResolution(res)));

        System.out.println("\n=== 4. Захват в лямбде (effectively final) и TournamentJournal ===");
        int minWins = 1;
        long countAtLeastOne = records.stream().filter(r -> r.wins() >= minWins).count();
        // minWins = 3; // НЕ скомпилируется в Java: локальная переменная в лямбде должна быть effectively final!
        System.out.println("count с effectively final minWins=1: " + countAtLeastOne);

        TournamentJournal journal = new TournamentJournal(25, records);
        System.out.println("TournamentJournal.countLongGames() (>= " + journal.getThreshold()
                + " мин): " + journal.countLongGames());

        System.out.println("\n=== 5. Function<T, R> в поле класса: смена поведения лямбдами ===");
        LambdaScorer scorer = new LambdaScorer(
                r -> TournamentPoints.of(1, 0).times(r.wins()).plus(TournamentPoints.of(0, 1).times(r.draws())));
        System.out.println("Классическая лямбда для Алисы (3 победы, 1 ничья): " + scorer.evaluate(records.get(0)));

        scorer.setFormula(
                r -> TournamentPoints.of(3, 0).times(r.wins()).plus(TournamentPoints.of(1, 0).times(r.draws())));
        System.out.println("Лямбда Бильбао для Алисы (3 победы, 1 ничья):      " + scorer.evaluate(records.get(0)));

        System.out.println("\n=== Завершение main ===");
    }
}
