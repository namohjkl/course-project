package tournament;

/**
 * Протокол тура: организатор записывает в него итоги матчей.
 * Ресурс освобождается явно через close() в try-with-resources, деструктора в Java нет.
 */
public class MatchProtocol implements AutoCloseable {
    private final String title;
    private int records;
    private boolean open = true;

    public MatchProtocol(String title) {
        this.title = title;
        System.out.println("[+] Протокол открыт: " + title);
    }

    public void write(Match match) {
        if (!open) {
            System.out.println("[правило] Протокол \"" + title + "\" уже закрыт, запись отклонена");
            return;
        }
        records++;
        System.out.println("    #" + records + " " + match);
    }

    public boolean isOpen() {
        return open;
    }

    @Override
    public void close() {
        open = false;
        System.out.println("[-] Протокол закрыт: " + title + " (записей: " + records + ")");
    }

    @Override
    public String toString() {
        return "Протокол{" + title + "} записей=" + records + ", открыт=" + open;
    }
}
