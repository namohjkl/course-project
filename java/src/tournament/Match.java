package tournament;

/**
 * Матч между двумя игроками.
 * Игроки приходят снаружи готовыми (агрегация), результат матч создаёт сам (композиция).
 */
public class Match {

    public enum State {
        PLANNED,
        IN_PROGRESS,
        FINISHED
    }

    private final Player first;   // агрегация: создан снаружи
    private final Player second;  // агрегация: создан снаружи
    private final Result result;  // композиция: создаётся здесь и наружу не отдаётся
    private State state = State.PLANNED;

    public Match(Player first, Player second) {
        this.first = first;
        this.second = second;
        this.result = new Result();
        if (first == null || second == null) {
            System.out.println("[error] Match created without one of the players");
        } else if (first == second) {
            System.out.println("[error] A player can't play against himself");
        }
        System.out.println("[+] Match created: " + nameOf(first) + " vs " + nameOf(second));
    }

    /** PLANNED -> IN_PROGRESS. */
    public boolean start() {
        if (state != State.PLANNED) {
            System.out.println("[rule] Can't start: match is " + state + ", not PLANNED");
            return false;
        }
        if (first == null || second == null || first == second) {
            System.out.println("[rule] Can't start: the match needs two different players");
            return false;
        }
        state = State.IN_PROGRESS;
        System.out.println("Match started: " + first.getName() + " vs " + second.getName());
        return true;
    }

    /** IN_PROGRESS -> FINISHED, результат фиксируется и статистика обновляется один раз. */
    public boolean finish(Result.Outcome outcome) {
        if (state != State.IN_PROGRESS) {
            System.out.println("[rule] Can't finish: match is " + state + ", not IN_PROGRESS");
            return false;
        }
        if (!result.record(outcome)) {
            return false;
        }
        state = State.FINISHED;
        switch (outcome) {
            case FIRST_WIN -> {
                first.addWin();
                second.addLoss();
            }
            case SECOND_WIN -> {
                first.addLoss();
                second.addWin();
            }
            case DRAW -> {
                first.addDraw();
                second.addDraw();
            }
            default -> {
            }
        }
        System.out.println("Match finished: " + outcome);
        return true;
    }

    public State getState() {
        return state;
    }

    /** Доступ к части только через методы целого. */
    public boolean hasResult() {
        return result.isSet();
    }

    public Result.Outcome getOutcome() {
        return result.getOutcome();
    }

    private static String nameOf(Player player) {
        return player == null ? "null" : player.getName();
    }

    @Override
    public String toString() {
        return "Match{" + nameOf(first) + " vs " + nameOf(second) + "} state=" + state
                + " result=" + result;
    }
}
