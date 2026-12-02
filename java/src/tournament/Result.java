package tournament;

/**
 * Результат матча. Создаётся только самим матчем (композиция) и наружу не выдаётся.
 */
public class Result {

    public enum Outcome {
        NONE,
        FIRST_WIN,
        SECOND_WIN,
        DRAW
    }

    private Outcome outcome = Outcome.NONE;

    Result() {
        System.out.println("[+] Result created (part of a match)");
    }

    /**
     * Фиксирует исход. Зафиксированный результат изменить нельзя.
     *
     * @return true, если исход записан
     */
    boolean record(Outcome newOutcome) {
        if (newOutcome == null || newOutcome == Outcome.NONE) {
            System.out.println("[rule] Can't record an empty outcome");
            return false;
        }
        if (isSet()) {
            System.out.println("[rule] Result is already recorded and can't be changed");
            return false;
        }
        outcome = newOutcome;
        return true;
    }

    Outcome getOutcome() {
        return outcome;
    }

    boolean isSet() {
        return outcome != Outcome.NONE;
    }

    @Override
    public String toString() {
        return outcome.toString();
    }
}
