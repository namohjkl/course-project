package tournament;

import java.util.Objects;

public class ChessGame extends BaseGame implements TimedGame {
    private String timeControl;
    private final boolean allowDraw;
    private boolean clockRunning;

    public ChessGame() {
        this("Chess", new Ruleset("FIDE-STD", 15), "15+10", true);
    }

    public ChessGame(String title, Ruleset ruleset, String timeControl, boolean allowDraw) {
        super(title, ruleset);
        this.timeControl = (timeControl == null || timeControl.isEmpty()) ? "15+10" : timeControl;
        this.allowDraw = allowDraw;
        System.out.println("[ctor] ChessGame (" + this.timeControl + ")");
    }

    public ChessGame(ChessGame other) {
        super(other.getTitle(), new Ruleset(other.getRulesetInternal()));
        this.timeControl = other.timeControl;
        this.allowDraw = other.allowDraw;
        System.out.println("[ctor] ChessGame(deep copy) from #" + other.getGameId());
    }

    // Скрывает BaseGame.categoryLabel() (раннее связывание для static-методов в Java).
    public static String categoryLabel() {
        return "Chess discipline (ChessGame.categoryLabel)";
    }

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
    public String getClockSpec() {
        return "Chess Fischer clock (" + timeControl + ")";
    }

    @Override
    public void startClock(String roundLabel) {
        if (clockRunning) {
            throw new MatchStateException("clock is already running for '" + getTitle() + "'");
        }
        clockRunning = true;
        System.out.println("[clock] Started " + getClockSpec() + " for " + getTitle()
                + " (" + roundLabel + ")");
    }

    @Override
    public boolean isClockRunning() {
        return clockRunning;
    }

    @Override
    public void stopClock() {
        if (!clockRunning) {
            throw new MatchStateException("clock is not running for '" + getTitle() + "'");
        }
        clockRunning = false;
        System.out.println("[clock] Stopped clock for " + getTitle());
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
