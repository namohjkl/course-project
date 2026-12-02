package tournament;

public class Match {

    public enum State {
        PLANNED,
        IN_PROGRESS,
        FINISHED
    }

    private final Player first;
    private final Player second;
    private final Result result;
    private State state = State.PLANNED;

    public Match(Player first, Player second) {
        if (first == null || second == null) {
            throw new InvalidParticipantException("match requires two registered players (null reference)");
        }
        if (first == second) {
            throw new InvalidParticipantException(
                    "player '" + first.getName() + "' cannot play against himself");
        }
        this.first = first;
        this.second = second;
        this.result = new Result();
        System.out.println("[+] Match created: " + first.getName() + " vs " + second.getName());
    }

    public void start() {
        if (state != State.PLANNED) {
            throw new MatchStateException("cannot start match in state " + state);
        }
        state = State.IN_PROGRESS;
        System.out.println("Match started: " + first.getName() + " vs " + second.getName());
    }

    public void finish(Result.Outcome outcome) {
        if (state != State.IN_PROGRESS) {
            throw new MatchStateException("cannot finish match in state " + state + " (must be IN_PROGRESS)");
        }
        if (outcome == null || outcome == Result.Outcome.NONE) {
            throw new MatchStateException("cannot finish match with empty outcome (NONE)");
        }
        if (!result.record(outcome)) {
            throw new MatchStateException("match result is already recorded and immutable");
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
        return "Match{" + first.getName() + " vs " + second.getName() + "} state=" + state
                + " result=" + result;
    }
}
