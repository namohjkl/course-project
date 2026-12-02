package tournament;

import java.util.List;

public class TournamentJournal {
    private final int longGameThreshold;
    private final List<MatchRecord> records;

    public TournamentJournal(int longGameThreshold, List<MatchRecord> records) {
        this.longGameThreshold = longGameThreshold;
        this.records = List.copyOf(records);
    }

    public int getThreshold() {
        return longGameThreshold;
    }

    public long countLongGames() {
        return records.stream()
                .filter(rec -> !rec.disqualified() && rec.durationMinutes() >= this.longGameThreshold)
                .count();
    }
}
