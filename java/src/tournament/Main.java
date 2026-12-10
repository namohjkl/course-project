package tournament;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Конструкторы (super / this) и переопределение (с super и без) + final ===");
        ChessGame chess = new ChessGame("Большие шахматы", new Ruleset("FIDE-2026", 60), "60+30", true);
        CheckersGame checkers = new CheckersGame(
                "Международные шашки", new Ruleset("IDF-100", 20), "Международные", 10, true);
        ChessGame defaultChess = new ChessGame();

        System.out.println("ChessGame (вызывает super.describe): " + chess);
        System.out.println("CheckersGame (final, без super):     " + checkers);
        System.out.println("ChessGame по умолчанию (this(...)):  " + defaultChess);

        System.out.println("\n=== 2. Поверхностная копия против глубокой копии ===");
        ChessGame original = new ChessGame("Осенний опен", new Ruleset("OPEN-2026", 10), "10+5", true);

        ChessGame shallow = original.shallowCopy();
        shallow.updateRuleset("OPEN-CHANGED", 3);
        System.out.println("После изменения регламента через поверхностную копию:");
        System.out.println("  оригинал: " + original);
        System.out.println("  поверхн.: " + shallow);

        ChessGame deepCopy = new ChessGame(original);
        deepCopy.updateRuleset("DEEP-PRIVATE", 30);
        System.out.println("После изменения регламента через глубокую копию:");
        System.out.println("  оригинал: " + original);
        System.out.println("  глубокая: " + deepCopy);

        BaseGame polyClone = original.deepCopy();
        polyClone.updateRuleset("CLONED-90", 90);
        System.out.println("После изменения регламента через deepCopy():");
        System.out.println("  оригинал: " + original);
        System.out.println("  клон:     " + polyClone);

        System.out.println("\n=== 3. Сравнение по содержимому: equals и hashCode ===");
        ChessGame sameA = new ChessGame("Кубок города", new Ruleset("CLUB-1", 15), "15+10", true);
        ChessGame sameB = new ChessGame("Кубок города", new Ruleset("CLUB-2", 20), "15+10", true);
        ChessGame diffC = new ChessGame("Кубок города", new Ruleset("CLUB-1", 15), "3+2", true);
        System.out.println("sameA == sameB (разные объекты):  " + (sameA == sameB));
        System.out.println("sameA.equals(sameB):              " + sameA.equals(sameB));
        System.out.println("hashCode совпадает (sameA,sameB): " + (sameA.hashCode() == sameB.hashCode()));
        System.out.println("sameA.equals(diffC):              " + sameA.equals(diffC));

        System.out.println("\n=== 4. this (цепочка и передача в каталог) и массив BaseGame[] ===");
        sameA.setTimeControl("10+0").setTimeControl("5+3");
        TournamentCatalog catalog = new TournamentCatalog("Главный фестиваль");

        BaseGame[] games = new BaseGame[] {
            sameA,
            new CheckersGame("Русские шашки", new Ruleset("IDF-64", 15), "Русские", 8, true),
            checkers
        };

        for (BaseGame g : games) {
            System.out.println("  доска=" + g.getBoardSize() + "x" + g.getBoardSize()
                    + ", ничья=" + g.getDrawPoints() + " | " + g.describe());
            g.registerIn(catalog);
        }

        System.out.println("Всего создано игр (статический счётчик): " + BaseGame.getCreatedCount());
        catalog.printAll();

        System.out.println("\n=== 5. Связь с классами ЛР 3 (Player, Match) ===");
        Player alisa = new Player("Алиса");
        Player boris = new Player("Борис");
        Match round1 = new Match(alisa, boris);
        round1.start();
        round1.finish(Result.Outcome.FIRST_WIN);
        System.out.println(alisa);
        System.out.println(boris);

        System.out.println("\n=== Завершение main ===");
    }
}
