package tournament;

public class MatchStateException extends TournamentException {
    private static final long serialVersionUID = 1L;

    public MatchStateException(String details) {
        super("Match state violation: " + details);
    }
}
