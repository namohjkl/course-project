package tournament;

public final class BilbaoScoringPolicy implements ScoringPolicy {
    @Override
    public String getPolicyName() {
        return "Бильбао (3 / 1 / 0)";
    }

    @Override
    public double winPoints() {
        return 3.0;
    }

    @Override
    public double drawPoints() {
        return 1.0;
    }

    @Override
    public double lossPoints() {
        return 0.0;
    }
}
