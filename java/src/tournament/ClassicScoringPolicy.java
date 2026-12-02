package tournament;

public final class ClassicScoringPolicy implements ScoringPolicy {
    @Override
    public String getPolicyName() {
        return "Классика ФИДЕ (1 / 0.5 / 0)";
    }

    @Override
    public double winPoints() {
        return 1.0;
    }

    @Override
    public double drawPoints() {
        return 0.5;
    }

    @Override
    public double lossPoints() {
        return 0.0;
    }
}
