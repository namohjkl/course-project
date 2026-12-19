package tournament;

import java.util.Objects;

public final class CheckersGame extends BaseGame implements TimedGame {
    private final String variant;
    private final int boardSize;
    private final boolean mandatoryCapture;
    private boolean clockRunning;

    public CheckersGame() {
        this("Шашки", new Ruleset("IDF-64", 10), "Русские", 8, true);
    }

    public CheckersGame(String title, Ruleset ruleset, String variant, int boardSize, boolean mandatoryCapture) {
        super(title, ruleset);
        this.variant = (variant == null || variant.isEmpty()) ? "Русские" : variant;
        this.boardSize = (boardSize == 10) ? 10 : 8;
        this.mandatoryCapture = mandatoryCapture;
        System.out.println("[конструктор] CheckersGame #" + getGameId() + " (" + this.variant + ")");
    }

    public CheckersGame(CheckersGame other) {
        super(other.getTitle(), new Ruleset(other.getRulesetInternal()));
        this.variant = other.variant;
        this.boardSize = other.boardSize;
        this.mandatoryCapture = other.mandatoryCapture;
        System.out.println("[конструктор] CheckersGame(глубокая копия) #" + getGameId() + " из #" + other.getGameId());
    }

    public String getVariant() {
        return variant;
    }

    public boolean isMandatoryCapture() {
        return mandatoryCapture;
    }

    @Override
    public int getBoardSize() {
        return boardSize;
    }

    @Override
    public double getDrawPoints() {
        return 0.5;
    }

    @Override
    public BaseGame deepCopy() {
        return new CheckersGame(this);
    }

    @Override
    public String describe() {
        return "Шашки (" + variant + ", " + boardSize + "x" + boardSize
                + ", обязательное взятие=" + (mandatoryCapture ? "да" : "нет")
                + ") | " + formatHeader();
    }

    @Override
    public String getClockSpec() {
        return "Турнирные часы для шашек (" + variant + ", " + getRulesetText() + ")";
    }

    @Override
    public void startClock(String roundLabel) {
        if (clockRunning) {
            throw new MatchStateException("часы уже запущены для «" + getTitle() + "»");
        }
        clockRunning = true;
        System.out.println("[часы] Запущены " + getClockSpec() + " для «" + getTitle()
                + "» (" + roundLabel + ")");
    }

    @Override
    public boolean isClockRunning() {
        return clockRunning;
    }

    @Override
    public void stopClock() {
        if (!clockRunning) {
            throw new MatchStateException("часы не запущены для «" + getTitle() + "»");
        }
        clockRunning = false;
        System.out.println("[часы] Остановлены часы для «" + getTitle() + "»");
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }
        if (!(obj instanceof CheckersGame other)) {
            return false;
        }
        return boardSize == other.boardSize
                && mandatoryCapture == other.mandatoryCapture
                && getTitle().equals(other.getTitle())
                && variant.equals(other.variant);
    }

    @Override
    public int hashCode() {
        return Objects.hash(getTitle(), variant, boardSize, mandatoryCapture);
    }
}
