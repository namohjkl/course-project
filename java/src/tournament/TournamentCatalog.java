package tournament;

import java.util.ArrayList;
import java.util.List;

public class TournamentCatalog {
    private final String name;
    private final List<String> entries = new ArrayList<>();

    public TournamentCatalog(String name) {
        this.name = (name == null || name.isEmpty()) ? "Club Tournament" : name;
    }

    public void record(BaseGame game) {
        String text = game.describe();
        entries.add(text);
        System.out.println("[catalog:" + name + "] registered: " + text);
    }

    public void printAll() {
        System.out.println("Catalog '" + name + "' (" + entries.size() + " games):");
        for (int i = 0; i < entries.size(); i++) {
            System.out.println("  " + (i + 1) + ". " + entries.get(i));
        }
    }
}
