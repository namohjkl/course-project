package tournament;

/**
 * Матч между двумя игроками.
 * Игроки приходят снаружи готовыми (агрегация), результат матч создаёт сам (композиция).
 */
public class Match {

    public enum State {
        PLANNED("запланирован"),
        IN_PROGRESS("идёт"),
        FINISHED("завершён");

        private final String label;

        State(String label) {
            this.label = label;
        }

        @Override
        public String toString() {
            return label;
        }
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
            System.out.println("[ошибка] Матч создан без одного из игроков");
        } else if (first == second) {
            System.out.println("[ошибка] Игрок не может играть против самого себя");
        }
        System.out.println("[+] Создан матч: " + nameOf(first) + " против " + nameOf(second));
    }

    /** Запланирован -> идёт. */
    public boolean start() {
        if (state != State.PLANNED) {
            System.out.println("[правило] Нельзя начать матч: состояние «" + state + "», ожидается «запланирован»");
            return false;
        }
        if (first == null || second == null || first == second) {
            System.out.println("[правило] Нельзя начать матч: нужны два разных игрока");
            return false;
        }
        state = State.IN_PROGRESS;
        System.out.println("Матч начат: " + first.getName() + " против " + second.getName());
        return true;
    }

    /** Идёт -> завершён, результат фиксируется и статистика обновляется один раз. */
    public boolean finish(Result.Outcome outcome) {
        if (state != State.IN_PROGRESS) {
            System.out.println("[правило] Нельзя завершить матч: состояние «" + state + "», ожидается «идёт»");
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
        System.out.println("Матч завершён: " + outcome);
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
        return player == null ? "не задан" : player.getName();
    }

    @Override
    public String toString() {
        return "Матч{" + nameOf(first) + " против " + nameOf(second) + "} состояние=" + state
                + ", результат=" + result;
    }
}
