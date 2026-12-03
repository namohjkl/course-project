package tournament;

import java.util.Objects;
import java.util.function.Function;

// Аналог std::function в поле: Function<MatchRecord, TournamentPoints>.
public class LambdaScorer {
    private Function<MatchRecord, TournamentPoints> formula;

    public LambdaScorer(Function<MatchRecord, TournamentPoints> formula) {
        this.formula = Objects.requireNonNull(formula, "Формула не может быть null");
    }

    public void setFormula(Function<MatchRecord, TournamentPoints> formula) {
        this.formula = Objects.requireNonNull(formula, "Формула не может быть null");
    }

    public TournamentPoints evaluate(MatchRecord record) {
        return formula.apply(record);
    }
}
