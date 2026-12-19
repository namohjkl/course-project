package tournament;

public final class ExhibitionGame extends BaseGame {
    private final String hostName;
    private final int boardSize;

    public ExhibitionGame(String title, Ruleset ruleset, String hostName, int boardSize) {
        super(title, ruleset);
        this.hostName = (hostName == null || hostName.isBlank()) ? "Ведущий клуба" : hostName;
        this.boardSize = (boardSize == 10) ? 10 : 8;
        System.out.println("[конструктор] ExhibitionGame #" + getGameId() + " (ведущий=" + this.hostName + ")");
    }

    @Override
    public int getBoardSize() {
        return boardSize;
    }

    @Override
    public double getDrawPoints() {
        return 0.0;
    }

    @Override
    public BaseGame deepCopy() {
        return new ExhibitionGame(getTitle(), new Ruleset(getRulesetInternal()), hostName, boardSize);
    }

    @Override
    public String describe() {
        return super.describe() + ", показательная (без часов), ведущий=" + hostName;
    }
}
