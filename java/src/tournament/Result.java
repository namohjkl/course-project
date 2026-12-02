package tournament;

/**
 * Результат матча. Создаётся только самим матчем (композиция) и наружу не выдаётся.
 */
public class Result {

    public enum Outcome {
        NONE("нет"),
        FIRST_WIN("победа первого"),
        SECOND_WIN("победа второго"),
        DRAW("ничья");

        private final String label;

        Outcome(String label) {
            this.label = label;
        }

        @Override
        public String toString() {
            return label;
        }
    }

    private Outcome outcome = Outcome.NONE;

    Result() {
        System.out.println("[+] Создан результат (часть матча)");
    }

    /**
     * Фиксирует исход. Зафиксированный результат изменить нельзя.
     *
     * @return true, если исход записан
     */
    boolean record(Outcome newOutcome) {
        if (newOutcome == null || newOutcome == Outcome.NONE) {
            System.out.println("[правило] Нельзя зафиксировать пустой результат");
            return false;
        }
        if (isSet()) {
            System.out.println("[правило] Результат уже зафиксирован и не может быть изменён");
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
