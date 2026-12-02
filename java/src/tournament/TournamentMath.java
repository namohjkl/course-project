package tournament;

// Обобщённый метод с ограничением типа <T extends Number>.
public final class TournamentMath {
    private TournamentMath() {
    }

    public static <T extends Number> double winRatePercent(T scored, T possible) {
        double denom = possible.doubleValue();
        if (denom <= 0.0) {
            throw new IllegalArgumentException("winRatePercent: possible must be positive");
        }
        return 100.0 * scored.doubleValue() / denom;
    }
}
