package tournament;

public final class KnockoutScoringPolicy implements ScoringPolicy {
    @Override
    public String getPolicyName() {
        return "На выбывание (2 / 0 / 0)";
    }

    @Override
    public double winPoints() {
        return 2.0;
    }

    @Override
    public double drawPoints() {
        return 0.0;
    }

    @Override
    public double lossPoints() {
        return 0.0;
    }
}
