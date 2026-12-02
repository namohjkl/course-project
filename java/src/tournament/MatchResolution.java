package tournament;

// Аналог std::variant в Java 21+: sealed interface + record + исчерпывающий switch.
public sealed interface MatchResolution
        permits MatchResolution.NormalWin,
                MatchResolution.AgreedDraw,
                MatchResolution.TechnicalForfeit {

    record NormalWin(String winner, int moves, TournamentPoints award) implements MatchResolution {
    }

    record AgreedDraw(int moves, TournamentPoints award) implements MatchResolution {
    }

    record TechnicalForfeit(String absentPlayer, String reason) implements MatchResolution {
    }
}
