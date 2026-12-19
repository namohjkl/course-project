package tournament;

public abstract class BaseGame implements Comparable<BaseGame> {
    private static int lastGameId = 0;

    private final int gameId;
    private final String title;
    private final Ruleset ruleset;

    protected BaseGame(String title, Ruleset ruleset) {
        this.gameId = nextGameId();
        this.title = (title == null || title.isEmpty()) ? "Без названия" : title;
        this.ruleset = (ruleset != null) ? ruleset : new Ruleset();
        System.out.println("[конструктор] BaseGame #" + this.gameId + ": " + this.title);
    }

    public static int nextGameId() {
        return ++lastGameId;
    }

    public static int getCreatedCount() {
        return lastGameId;
    }

    // Статический метод — раннее связывание (выбирается по типу ссылки на этапе компиляции).
    public static String categoryLabel() {
        return "Базовая настольная игра (раннее связывание: BaseGame.categoryLabel)";
    }

    public final int getGameId() {
        return gameId;
    }

    public final String getTitle() {
        return title;
    }

    public String getRulesetText() {
        return ruleset.toString();
    }

    protected Ruleset getRulesetInternal() {
        return ruleset;
    }

    protected String formatHeader() {
        return "#" + gameId + " " + title + " [" + ruleset + "]";
    }

    public void updateRuleset(String newCode, int newMinutes) {
        ruleset.setCode(newCode);
        ruleset.setMinutesPerPlayer(newMinutes);
    }

    public void registerIn(TournamentCatalog catalog) {
        catalog.record(this);
    }

    public abstract int getBoardSize();

    public abstract double getDrawPoints();

    public abstract BaseGame deepCopy();

    public String describe() {
        return formatHeader() + ", доска " + getBoardSize() + "x" + getBoardSize();
    }

    // Стандартный интерфейс Comparable<BaseGame>: упорядочивание игр по названию, затем по ID.
    @Override
    public int compareTo(BaseGame other) {
        int byTitle = this.title.compareToIgnoreCase(other.title);
        if (byTitle != 0) {
            return byTitle;
        }
        return Integer.compare(this.gameId, other.gameId);
    }

    @Override
    public String toString() {
        return describe();
    }
}
