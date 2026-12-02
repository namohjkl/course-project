package tournament;

import java.util.Objects;

public class Ruleset {
    private String code;
    private int minutesPerPlayer;

    public Ruleset() {
        this("STD-00", 15);
    }

    public Ruleset(String code, int minutesPerPlayer) {
        this.code = (code == null || code.isEmpty()) ? "STD-00" : code;
        this.minutesPerPlayer = Math.max(1, minutesPerPlayer);
    }

    public Ruleset(Ruleset other) {
        this(other.code, other.minutesPerPlayer);
    }

    public String getCode() {
        return code;
    }

    public int getMinutesPerPlayer() {
        return minutesPerPlayer;
    }

    public void setCode(String code) {
        if (code != null && !code.isEmpty()) {
            this.code = code;
        }
    }

    public void setMinutesPerPlayer(int minutesPerPlayer) {
        if (minutesPerPlayer > 0) {
            this.minutesPerPlayer = minutesPerPlayer;
        }
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }
        if (!(obj instanceof Ruleset other)) {
            return false;
        }
        return minutesPerPlayer == other.minutesPerPlayer && code.equals(other.code);
    }

    @Override
    public int hashCode() {
        return Objects.hash(code, minutesPerPlayer);
    }

    @Override
    public String toString() {
        return code + ", " + minutesPerPlayer + " мин";
    }
}
