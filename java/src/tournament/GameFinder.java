package tournament;

import java.util.List;

public final class GameFinder {
    private GameFinder() {
    }

    public static BaseGame find(List<BaseGame> games, String title) {
        return games.stream()
                .filter(game -> game != null && game.getTitle().equals(title))
                .findFirst()
                .orElse(null);
    }

    public static BaseGame find(List<BaseGame> games, int gameId) {
        return games.stream()
                .filter(game -> game != null && game.getGameId() == gameId)
                .findFirst()
                .orElse(null);
    }
}
