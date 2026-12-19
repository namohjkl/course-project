package tournament;

import java.lang.ref.WeakReference;

public class Main {

    public static void main(String[] args) {
        System.out.println("=== 1. Игроки создаются вне матчей ===");
        Player alisa = new Player("Алиса");
        Player boris = new Player("Борис");
        System.out.println(alisa);
        System.out.println(boris);

        System.out.println();
        System.out.println("=== 2. Композиция: матч сам создаёт свой результат ===");
        Match firstMatch = new Match(alisa, boris);
        System.out.println(firstMatch);
        firstMatch.start();
        firstMatch.finish(Result.Outcome.DRAW);
        System.out.println("результат задан=" + firstMatch.hasResult() + ", исход=" + firstMatch.getOutcome());
        System.out.println(firstMatch);

        System.out.println();
        System.out.println("=== 3. Агрегация: игроки переживают матч ===");
        {
            Match localMatch = new Match(alisa, boris);
            localMatch.start();
            localMatch.finish(Result.Outcome.FIRST_WIN);
        }
        System.out.println("Блок завершён, сообщений деструктора нет — матч просто стал недостижимым.");
        System.out.println("Игроки живы и сохраняют свою статистику:");
        System.out.println(alisa);
        System.out.println(boris);

        System.out.println();
        System.out.println("=== 4. Проверка правила: нельзя завершить незапущенный матч ===");
        Match ruleMatch = new Match(alisa, boris);
        System.out.println(ruleMatch);
        ruleMatch.finish(Result.Outcome.SECOND_WIN);
        System.out.println(ruleMatch);
        ruleMatch.start();
        ruleMatch.finish(Result.Outcome.SECOND_WIN);
        ruleMatch.start();
        System.out.println(ruleMatch);
        Match selfMatch = new Match(alisa, alisa);
        selfMatch.start();

        System.out.println();
        System.out.println("=== 5. Ссылки и копии ===");
        Player sameBoris = boris;
        System.out.println("до изменения: " + boris);
        sameBoris.addWin();
        System.out.println("после sameBoris.addWin(): " + boris);
        System.out.println("boris == sameBoris (один объект): " + (boris == sameBoris));
        Player otherBoris = new Player("Борис");
        System.out.println("boris == otherBoris (то же имя, другой объект): " + (boris == otherBoris));

        System.out.println();
        System.out.println("=== 6. Массив ссылок ===");
        Player[] roster = new Player[3];
        System.out.println("roster[0] до заполнения: " + roster[0]);
        roster[0] = alisa;
        roster[1] = boris;
        roster[2] = new Player("Виктор");
        for (Player player : roster) {
            System.out.println("  " + player);
        }

        System.out.println();
        System.out.println("=== 7. Освобождение ресурса без деструктора (try-with-resources) ===");
        try (MatchProtocol protocol = new MatchProtocol("Тур 1")) {
            protocol.write(firstMatch);
            protocol.write(ruleMatch);
            System.out.println("    выходим из блока try...");
        }
        System.out.println("После try-with-resources: метод close() уже вызван.");

        System.out.println();
        System.out.println("=== 8. Сборщик мусора (WeakReference + System.gc) ===");
        Match temporary = new Match(roster[1], roster[2]);
        WeakReference<Match> watcher = new WeakReference<>(temporary);
        System.out.println("объект жив, пока есть ссылка: " + (watcher.get() != null));
        temporary = null;
        System.out.println("объект жив сразу после обнуления ссылки: " + (watcher.get() != null));
        System.gc();
        System.out.println("объект жив после System.gc(): " + (watcher.get() != null));
        System.out.println("игроки не затронуты: " + roster[1] + ", " + roster[2]);

        System.out.println();
        System.out.println("=== Завершение main ===");
    }
}
