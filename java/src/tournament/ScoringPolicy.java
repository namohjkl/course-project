package tournament;

public interface ScoringPolicy {
    String getPolicyName();

    double winPoints();

    double drawPoints();

    double lossPoints();
}
