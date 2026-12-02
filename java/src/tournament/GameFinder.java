package tournament;

import java.util.List;

// Перегрузка методов: одно имя find, разные типы параметров (String vs int).
public final class GameFinder {
    private GameFinder() {
    }

    public static BaseGame find(List<BaseGame> games, String title) {
        for (BaseGame game : games) {
            if (game != null && game.getTitle().equals(title)) {
                return game;
            }
        }
        return null;
    }

    public static BaseGame find(List<BaseGame> games, int gameId) {
        for (BaseGame game : games) {
            if (game != null && game.getGameId() == gameId) {
                return game;
            }
        }
        return null;
    }
}
