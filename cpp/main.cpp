#include "match.hpp"
#include "player.hpp"

#include <iostream>

int main()
{
    std::cout << "=== 1. Статические (стековые) объекты ===\n";
    Player alisa("Алиса");
    Player boris("Борис");
    alisa.PrintBrief();
    boris.PrintBrief();

    std::cout << "\n=== 2. Время жизни композиции (вложенный блок) ===\n";
    {
        Match localMatch(&alisa, &boris);
        localMatch.PrintState();
        localMatch.Start();
        localMatch.Finish(Result::Outcome::eDraw);
        localMatch.PrintState();
    } // Здесь уничтожается Match, а вместе с ним и его поле Result

    std::cout << "\nИгроки живы после выхода из блока:\n";
    alisa.PrintBrief();
    boris.PrintBrief();

    std::cout << "\n=== 3. Время жизни агрегации (агрегатор удалён, игроки живы) ===\n";
    Match* dynMatch = new Match(&alisa, &boris);
    dynMatch->Start();
    delete dynMatch;
    dynMatch = nullptr;

    std::cout << "После удаления Match вызываем метод Player:\n";
    alisa.PrintBrief();

    std::cout << "\n=== 4. Проверка правила предметной области ===\n";
    Match ruleMatch(&alisa, &boris);
    ruleMatch.PrintState();
    ruleMatch.Finish(Result::Outcome::eFirstWin); // нарушение: матч ещё не начат
    ruleMatch.Start();
    ruleMatch.Finish(Result::Outcome::eFirstWin); // корректно

    std::cout << "\n=== 5. Работа по ссылке и по указателю ===\n";
    Player& refAlisa = alisa;
    Player* ptrBoris = &boris;
    refAlisa.PrintBrief();
    ptrBoris->PrintBrief();

    std::cout << "\n=== 6. Динамический массив объектов (Player[]) ===\n";
    Player* playersArr = new Player[2];
    playersArr[0].PrintBrief();
    playersArr[1].PrintBrief();
    delete[] playersArr;
    playersArr = nullptr;

    std::cout << "\n=== 7. Массив динамических объектов (Player*[]) ===\n";
    Player** pDynArr = new Player*[2];
    pDynArr[0]       = new Player("Виктор");
    pDynArr[1]       = new Player("Глеб");
    pDynArr[0]->PrintBrief();
    pDynArr[1]->PrintBrief();
    delete pDynArr[0];
    pDynArr[0] = nullptr;
    delete pDynArr[1];
    pDynArr[1] = nullptr;
    delete[] pDynArr;
    pDynArr = nullptr;

    std::cout << "\n=== 8. Завершение программы (вызов деструкторов стековых объектов) ===\n";
    return 0;
}
