package tournament;

public record MatchRecord(
        String player,
        String gameTitle,
        int wins,
        int draws,
        int durationMinutes,
        boolean disqualified) {
}
