package tournament;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Constructors (super / this) & override (with/without super) + final ===");
        ChessGame chess = new ChessGame("Grand Chess", new Ruleset("FIDE-2026", 60), "60+30", true);
        CheckersGame checkers = new CheckersGame(
                "International Checkers", new Ruleset("IDF-100", 20), "International", 10, true);
        ChessGame defaultChess = new ChessGame();

        System.out.println("ChessGame (calls super.describe):    " + chess);
        System.out.println("CheckersGame (final, no super call): " + checkers);
        System.out.println("Default ChessGame (via this(...)):   " + defaultChess);

        System.out.println("\n=== 2. Shallow copy vs Deep copy ===");
        ChessGame original = new ChessGame("Autumn Open", new Ruleset("OPEN-2026", 10), "10+5", true);

        ChessGame shallow = original.shallowCopy();
        shallow.updateRuleset("OPEN-CHANGED", 3);
        System.out.println("After shallow copy ruleset change:");
        System.out.println("  original: " + original);
        System.out.println("  shallow:  " + shallow);

        ChessGame deepCopy = new ChessGame(original);
        deepCopy.updateRuleset("DEEP-PRIVATE", 30);
        System.out.println("After deep copy ruleset change:");
        System.out.println("  original: " + original);
        System.out.println("  deepCopy: " + deepCopy);

        BaseGame polyClone = original.deepCopy();
        polyClone.updateRuleset("CLONED-90", 90);
        System.out.println("After polymorphic deepCopy():");
        System.out.println("  original:  " + original);
        System.out.println("  polyClone: " + polyClone);

        System.out.println("\n=== 3. Content comparison: equals & hashCode ===");
        ChessGame sameA = new ChessGame("City Cup", new Ruleset("CLUB-1", 15), "15+10", true);
        ChessGame sameB = new ChessGame("City Cup", new Ruleset("CLUB-2", 20), "15+10", true);
        ChessGame diffC = new ChessGame("City Cup", new Ruleset("CLUB-1", 15), "3+2", true);
        System.out.println("sameA == sameB:                " + (sameA == sameB));
        System.out.println("sameA.equals(sameB):           " + sameA.equals(sameB));
        System.out.println("hashCode equal (sameA, sameB): " + (sameA.hashCode() == sameB.hashCode()));
        System.out.println("sameA.equals(diffC):           " + sameA.equals(diffC));

        System.out.println("\n=== 4. this (chaining & passing to another object) & polymorphic array ===");
        sameA.setTimeControl("10+0").setTimeControl("5+3");
        TournamentCatalog catalog = new TournamentCatalog("Main Festival");

        BaseGame[] games = new BaseGame[] {
            sameA,
            new CheckersGame("Russian Checkers", new Ruleset("IDF-64", 15), "Russian", 8, true),
            checkers
        };

        for (BaseGame g : games) {
            System.out.println("  board=" + g.getBoardSize() + "x" + g.getBoardSize()
                    + " drawPts=" + g.getDrawPoints() + " | " + g.describe());
            g.registerIn(catalog);
        }

        System.out.println("Total BaseGame objects created (static counter): " + BaseGame.getCreatedCount());
        catalog.printAll();

        System.out.println("\n=== 5. Integration with Lab 3 classes (Player, Match) ===");
        Player alice = new Player("Alice");
        Player bob = new Player("Bob");
        Match round1 = new Match(alice, bob);
        round1.start();
        round1.finish(Result.Outcome.FIRST_WIN);
        System.out.println(alice);
        System.out.println(bob);

        System.out.println("\n=== End of main ===");
    }
}
