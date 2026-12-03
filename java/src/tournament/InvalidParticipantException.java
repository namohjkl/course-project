package tournament;

public class InvalidParticipantException extends TournamentException {
    private static final long serialVersionUID = 1L;

    public InvalidParticipantException(String details) {
        super("Некорректный участник: " + details);
    }
}
