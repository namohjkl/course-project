package tournament;

public interface TimedGame {
    String getClockSpec();

    void startClock(String roundLabel);

    boolean isClockRunning();

    void stopClock();
}
