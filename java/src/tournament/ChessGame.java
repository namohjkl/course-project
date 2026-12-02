package tournament;

import java.util.Objects;

public class ChessGame extends BaseGame {
    private String timeControl;
    private final boolean allowDraw;

    public ChessGame() {
        this("Chess", new Ruleset("FIDE-STD", 15), "15+10", true);
    }

    public ChessGame(String title, Ruleset ruleset, String timeControl, boolean allowDraw) {
        super(title, ruleset);
        this.timeControl = (timeControl == null || timeControl.isEmpty()) ? "15+10" : timeControl;
        this.allowDraw = allowDraw;
        System.out.println("[ctor] ChessGame #" + getGameId() + " (" + this.timeControl + ")");
    }

    // Конструктор копирования: глубокая копия (создаёт свой Ruleset).
    public ChessGame(ChessGame other) {
        super(other.getTitle(), new Ruleset(other.getRulesetInternal()));
        this.timeControl = other.timeControl;
        this.allowDraw = other.allowDraw;
        System.out.println("[ctor] ChessGame(deep copy) #" + getGameId() + " from #" + other.getGameId());
    }

    // Поверхностная копия: разделяет ту же ссылку на Ruleset.
    public ChessGame shallowCopy() {
        return new ChessGame(getTitle(), getRulesetInternal(), timeControl, allowDraw);
    }

    public ChessGame setTimeControl(String timeControl) {
        if (timeControl != null && !timeControl.isEmpty()) {
            this.timeControl = timeControl;
        }
        return this;
    }

    public String getTimeControl() {
        return timeControl;
    }

    public boolean isDrawAllowed() {
        return allowDraw;
    }

    @Override
    public int getBoardSize() {
        return 8;
    }

    @Override
    public double getDrawPoints() {
        return allowDraw ? 0.5 : 0.0;
    }

    @Override
    public BaseGame deepCopy() {
        return new ChessGame(this);
    }

    @Override
    public String describe() {
        return super.describe() + ", chess control=" + timeControl
                + ", draw=" + (allowDraw ? "yes" : "no");
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }
        if (!(obj instanceof ChessGame other)) {
            return false;
        }
        return allowDraw == other.allowDraw
                && getTitle().equals(other.getTitle())
                && timeControl.equals(other.timeControl);
    }

    @Override
    public int hashCode() {
        return Objects.hash(getTitle(), timeControl, allowDraw);
    }
}
