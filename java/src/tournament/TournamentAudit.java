package tournament;

// Класс в том же пакете tournament: имеет доступ к package-private методу rawHalfPoints().
public final class TournamentAudit {
    private TournamentAudit() {
    }

    public static String inspectPoints(String playerName, TournamentPoints pts) {
        return "[audit] " + playerName + ": " + pts + " (internal halfPoints=" + pts.rawHalfPoints() + ")";
    }
}
