package tournament;

import java.util.ArrayList;
import java.util.List;

// Обобщённый класс с ограничением <T extends TimedGame> и обобщённым методом takeAll<U>.
public class TimedArena<T extends TimedGame> {
    private final String name;
    private final List<T> games = new ArrayList<>();

    public TimedArena(String name) {
        this.name = (name == null || name.isBlank()) ? "Main Arena" : name;
    }

    public void add(T game) {
        if (game != null) {
            games.add(game);
        }
    }

    public String getName() {
        return name;
    }

    public int size() {
        return games.size();
    }

    public T get(int index) {
        return games.get(index);
    }

    public int countRunningClocks() {
        int running = 0;
        for (T game : games) {
            if (game.isClockRunning()) {
                running++;
            }
        }
        return running;
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(games);
        games.clear();
        return released;
    }

    // Обобщённый метод со своим параметром типа U, помимо параметра класса T.
    public <U extends T> void takeAll(TimedArena<U> other) {
        games.addAll(other.releaseAll());
    }
}
