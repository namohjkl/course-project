package tournament;

import java.util.Objects;

public final class CheckersGame extends BaseGame {
    private final String variant;
    private final int boardSize;
    private final boolean mandatoryCapture;

    public CheckersGame() {
        this("Checkers", new Ruleset("IDF-64", 10), "Russian", 8, true);
    }

    public CheckersGame(String title, Ruleset ruleset, String variant, int boardSize, boolean mandatoryCapture) {
        super(title, ruleset);
        this.variant = (variant == null || variant.isEmpty()) ? "Russian" : variant;
        this.boardSize = (boardSize == 10) ? 10 : 8;
        this.mandatoryCapture = mandatoryCapture;
        System.out.println("[ctor] CheckersGame #" + getGameId() + " (" + this.variant + ")");
    }

    // Конструктор копирования (глубокая копия).
    public CheckersGame(CheckersGame other) {
        super(other.getTitle(), new Ruleset(other.getRulesetInternal()));
        this.variant = other.variant;
        this.boardSize = other.boardSize;
        this.mandatoryCapture = other.mandatoryCapture;
        System.out.println("[ctor] CheckersGame(deep copy) #" + getGameId() + " from #" + other.getGameId());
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

    // Переопределение полностью без вызова super.describe(), с использованием protected formatHeader().
    @Override
    public String describe() {
        return "Checkers (" + variant + ", " + boardSize + "x" + boardSize
                + ", mandatory capture=" + (mandatoryCapture ? "yes" : "no")
                + ") | " + formatHeader();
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
