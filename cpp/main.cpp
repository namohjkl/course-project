//
// ФАЙЛ main.cpp
//
#include "match.hpp"
#include "player.hpp"
#include "result.hpp"

#include <iostream>
#include <memory>
#include <utility>

namespace
{

// функция объектом не владеет и нигде его не сохраняет - поэтому ссылка допустима
void ShowByReference(const tournament::Player& player)
{
    std::cout << "  по ссылке:    ";
    player.PrintBrief();
}

// функция объектом не владеет и нигде его не сохраняет - поэтому обычный указатель допустим
void ShowByPointer(const tournament::Player* player)
{
    std::cout << "  по указателю: ";
    if (player != nullptr)
    {
        player->PrintBrief();
    }
}

} // namespace

int main()
{
    using tournament::Match;
    using tournament::Player;
    using tournament::Result;

    std::cout << std::boolalpha;

    std::cout << "=== 1. Игроки (shared_ptr: зарегистрированы в турнире) ===\n";
    auto alisa = std::make_shared<Player>("Алиса");
    auto boris = std::make_shared<Player>("Борис");
    alisa->PrintBrief();
    boris->PrintBrief();
    std::cout << "alisa.use_count() = " << alisa.use_count() << "\n";

    std::cout << "\n=== 2. Композиция: Result уничтожается вместе с Match (вложенный блок) ===\n";
    {
        Match localMatch(alisa, boris);
        localMatch.PrintState();
        localMatch.Start();
        localMatch.Finish(Result::Outcome::eDraw);
        std::cout << "результат задан=" << localMatch.HasResult()
                  << ", исход=" << Result::ToString(localMatch.GetOutcome()) << "\n";
        std::cout << "-- выход из блока --\n";
    }
    std::cout << "Игроки живы после уничтожения матча (агрегация):\n";
    alisa->PrintBrief();
    boris->PrintBrief();
    std::cout << "weak_ptr в Match не изменил use_count: " << alisa.use_count() << "\n";

    std::cout << "\n=== 3. unique_ptr: один владелец, std::move, без delete ===\n";
    {
        auto dynMatch = std::make_unique<Match>(alisa, boris);
        dynMatch->Start();

        auto organizerMatch = std::move(dynMatch);
        std::cout << "после std::move: dynMatch " << (dynMatch == nullptr ? "пуст" : "НЕ пуст") << "\n";
        organizerMatch->Finish(Result::Outcome::eFirstWin);
        organizerMatch->PrintState();
        std::cout << "-- выход из блока --\n";
    }
    std::cout << "Матч уничтожен через unique_ptr; игроки живы:\n";
    alisa->PrintBrief();

    std::cout << "\n=== 4. Проверка правила: нельзя завершить незапущенный матч ===\n";
    Match ruleMatch(alisa, boris);
    ruleMatch.PrintState();
    ruleMatch.Finish(Result::Outcome::eSecondWin);
    ruleMatch.Start();
    ruleMatch.Finish(Result::Outcome::eSecondWin);
    ruleMatch.Start();
    ruleMatch.PrintState();

    std::cout << "\n=== 5. shared_ptr: use_count растёт при копировании и падает при выходе ===\n";
    std::cout << "boris.use_count() = " << boris.use_count() << "\n";
    {
        auto secondOwner = boris;
        std::cout << "после копирования: boris.use_count() = " << boris.use_count() << "\n";
        secondOwner->AddWin();
        std::cout << "изменено через secondOwner, видно через boris: ";
        boris->PrintBrief();
        ShowByReference(*secondOwner);
        ShowByPointer(boris.get());
        std::cout << "-- выход из блока --\n";
    }
    std::cout << "после блока:       boris.use_count() = " << boris.use_count() << "\n";

    std::cout << "\n=== 6. weak_ptr: игрок снимается с турнира, матч это замечает ===\n";
    auto viktor = std::make_shared<Player>("Виктор");
    std::weak_ptr<Player> viktorWatcher = viktor;
    Match viktorMatch(viktor, boris);
    if (const auto locked = viktorWatcher.lock())
    {
        std::cout << "lock(): Виктор жив, use_count во время lock = " << viktor.use_count() << "\n";
    }
    std::cout << "Виктор снимается с турнира (последний владелец вызывает reset):\n";
    viktor.reset();
    if (const auto locked = viktorWatcher.lock())
    {
        locked->PrintBrief();
    }
    else
    {
        std::cout << "lock(): пустой указатель — Виктор больше не существует, expired="
                  << viktorWatcher.expired() << "\n";
    }
    viktorMatch.Start();
    viktorMatch.PrintState();

    std::cout << "\n=== 7. Динамический массив объектов: unique_ptr<Player[]> ===\n";
    {
        auto playersArr = std::make_unique<Player[]>(2);
        playersArr[0].PrintBrief();
        playersArr[1].PrintBrief();
        std::cout << "-- выход из блока --\n";
    }

    std::cout << "\n=== 8. Массив динамических объектов: unique_ptr<unique_ptr<Player>[]> ===\n";
    {
        auto pDynArr = std::make_unique<std::unique_ptr<Player>[]>(2);
        pDynArr[0]   = std::make_unique<Player>("Дмитрий");
        pDynArr[1]   = std::make_unique<Player>("Елена");
        pDynArr[0]->PrintBrief();
        pDynArr[1]->PrintBrief();
        std::cout << "-- выход из блока --\n";
    }

    std::cout << "\n=== Завершение main: оставшиеся объекты уничтожаются в обратном порядке ===\n";
    return 0;
}
