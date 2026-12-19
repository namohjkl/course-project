package tournament;

import java.util.Objects;

public class TournamentScorer {
    private final String tournamentName;
    private ScoringPolicy policy;

    public TournamentScorer(String tournamentName, ScoringPolicy policy) {
        this.tournamentName = (tournamentName == null || tournamentName.isBlank())
                ? "Unnamed Tournament"
                : tournamentName;
        this.policy = Objects.requireNonNull(policy, "Scoring policy must not be null");
    }

    public void setPolicy(ScoringPolicy policy) {
        this.policy = Objects.requireNonNull(policy, "Scoring policy must not be null");
    }

    public String getTournamentName() {
        return tournamentName;
    }

    public String getPolicyName() {
        return policy.getPolicyName();
    }

    public double calculatePoints(Player player) {
        return player.getWins() * policy.winPoints()
                + player.getDraws() * policy.drawPoints()
                + player.getLosses() * policy.lossPoints();
    }
}
