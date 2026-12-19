package tournament;

public class Player {
    private final String name;
    private int wins;
    private int draws;
    private int losses;

    public Player(String name) {
        if (name == null || name.isBlank()) {
            throw new InvalidParticipantException("имя игрока не может быть пустым");
        }
        this.name = name;
        System.out.println("[+] Создан игрок: " + this.name);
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
        return "Игрок{" + name + "} В:" + wins + " Н:" + draws + " П:" + losses + " очки=" + getPoints();
    }
}
