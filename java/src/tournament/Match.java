package tournament;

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

    private final Player first;
    private final Player second;
    private final Result result;
    private State state = State.PLANNED;

    public Match(Player first, Player second) {
        if (first == null || second == null) {
            throw new InvalidParticipantException("для матча нужны два зарегистрированных игрока (null)");
        }
        if (first == second) {
            throw new InvalidParticipantException(
                    "игрок «" + first.getName() + "» не может играть против самого себя");
        }
        this.first = first;
        this.second = second;
        this.result = new Result();
        System.out.println("[+] Создан матч: " + first.getName() + " против " + second.getName());
    }

    public void start() {
        if (state != State.PLANNED) {
            throw new MatchStateException("нельзя начать матч в состоянии «" + state + "»");
        }
        state = State.IN_PROGRESS;
        System.out.println("Матч начат: " + first.getName() + " против " + second.getName());
    }

    public void finish(Result.Outcome outcome) {
        if (state != State.IN_PROGRESS) {
            throw new MatchStateException("нельзя завершить матч в состоянии «" + state + "» (ожидается «идёт»)");
        }
        if (outcome == null || outcome == Result.Outcome.NONE) {
            throw new MatchStateException("нельзя завершить матч с пустым исходом");
        }
        if (!result.record(outcome)) {
            throw new MatchStateException("результат матча уже зафиксирован и неизменяем");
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
    }

    public State getState() {
        return state;
    }

    public boolean hasResult() {
        return result.isSet();
    }

    public Result.Outcome getOutcome() {
        return result.getOutcome();
    }

    @Override
    public String toString() {
        return "Матч{" + first.getName() + " против " + second.getName() + "} состояние=" + state
                + ", результат=" + result;
    }
}
