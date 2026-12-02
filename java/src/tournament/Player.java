package tournament;

public class Player {
    private final String name;
    private int wins;
    private int draws;
    private int losses;

    public Player(String name) {
        if (name == null || name.isBlank()) {
            throw new InvalidParticipantException("player name must not be empty");
        }
        this.name = name;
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
