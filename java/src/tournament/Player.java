package tournament;

/**
 * Участник турнира. Существует независимо от матчей, в которых играет.
 */
public class Player {
    private static final String DEFAULT_NAME = "noname";

    private final String name;
    private int wins;
    private int draws;
    private int losses;

    public Player(String name) {
        if (name == null || name.isBlank()) {
            System.out.println("[rule] Player name must not be empty, \"" + DEFAULT_NAME + "\" is used");
            this.name = DEFAULT_NAME;
        } else {
            this.name = name;
        }
        System.out.println("[+] Player created: " + this.name);
    }

    public String getName() {
        return name;
    }

    public int getWins() {
        return wins;
    }

    public int getDraws() {
        return draws;
    }

    public int getLosses() {
        return losses;
    }

    /** Турнирные очки по регламенту: 1 за победу, 0.5 за ничью, 0 за поражение. */
    public double getPoints() {
        return wins + 0.5 * draws;
    }

    public void addWin() {
        wins++;
    }

    public void addDraw() {
        draws++;
    }

    public void addLoss() {
        losses++;
    }

    @Override
    public String toString() {
        return "Player{" + name + "} W:" + wins + " D:" + draws + " L:" + losses + " points=" + getPoints();
    }
}
