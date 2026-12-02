package tournament;

public record TournamentPoints(int halfPoints) implements Comparable<TournamentPoints> {

    public static TournamentPoints of(int whole, int halves) {
        return new TournamentPoints(whole * 2 + halves);
    }

    public static TournamentPoints of(int whole) {
        return new TournamentPoints(whole * 2);
    }

    public TournamentPoints plus(TournamentPoints other) {
        return new TournamentPoints(this.halfPoints + other.halfPoints);
    }

    public TournamentPoints times(int multiplier) {
        return new TournamentPoints(this.halfPoints * multiplier);
    }

    public double toDouble() {
        return halfPoints / 2.0;
    }

    // Доступ в пределах пакета (без модификатора) — ближайший аналог friend в Java.
    int rawHalfPoints() {
        return halfPoints;
    }

    @Override
    public int compareTo(TournamentPoints other) {
        return Integer.compare(this.halfPoints, other.halfPoints);
    }

    @Override
    public String toString() {
        int whole = halfPoints / 2;
        int rem = Math.abs(halfPoints) % 2;
        return whole + (rem != 0 ? ".5" : ".0") + " очк.";
    }
}
