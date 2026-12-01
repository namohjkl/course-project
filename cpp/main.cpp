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
    std::cout << "  by reference: ";
    player.PrintBrief();
}

// функция объектом не владеет и нигде его не сохраняет - поэтому обычный указатель допустим
void ShowByPointer(const tournament::Player* player)
{
    std::cout << "  by pointer:   ";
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

    std::cout << "=== 1. Players (shared_ptr: registered in the tournament) ===\n";
    auto alice = std::make_shared<Player>("Alice");
    auto bob   = std::make_shared<Player>("Bob");
    alice->PrintBrief();
    bob->PrintBrief();
    std::cout << "alice.use_count() = " << alice.use_count() << "\n";

    std::cout << "\n=== 2. Composition: Result dies together with Match (nested block) ===\n";
    {
        Match localMatch(alice, bob);
        localMatch.PrintState();
        localMatch.Start();
        localMatch.Finish(Result::Outcome::eDraw);
        std::cout << "HasResult=" << localMatch.HasResult()
                  << " outcome=" << Result::ToString(localMatch.GetOutcome()) << "\n";
        std::cout << "-- leaving block --\n";
    }
    std::cout << "Players are alive after the match is destroyed (aggregation):\n";
    alice->PrintBrief();
    bob->PrintBrief();
    std::cout << "weak_ptr in Match did not change use_count: " << alice.use_count() << "\n";

    std::cout << "\n=== 3. unique_ptr: single owner, std::move, no delete ===\n";
    {
        auto dynMatch = std::make_unique<Match>(alice, bob);
        dynMatch->Start();

        auto organizerMatch = std::move(dynMatch);
        std::cout << "after std::move: dynMatch is " << (dynMatch == nullptr ? "empty" : "NOT empty") << "\n";
        organizerMatch->Finish(Result::Outcome::eFirstWin);
        organizerMatch->PrintState();
        std::cout << "-- leaving block --\n";
    }
    std::cout << "Match was destroyed by unique_ptr; players are alive:\n";
    alice->PrintBrief();

    std::cout << "\n=== 4. Rule check: can't finish a match that is not started ===\n";
    Match ruleMatch(alice, bob);
    ruleMatch.PrintState();
    ruleMatch.Finish(Result::Outcome::eSecondWin);
    ruleMatch.Start();
    ruleMatch.Finish(Result::Outcome::eSecondWin);
    ruleMatch.Start();
    ruleMatch.PrintState();

    std::cout << "\n=== 5. shared_ptr: use_count grows on copy and drops when the copy dies ===\n";
    std::cout << "bob.use_count() = " << bob.use_count() << "\n";
    {
        auto secondOwner = bob;
        std::cout << "after copy:      bob.use_count() = " << bob.use_count() << "\n";
        secondOwner->AddWin();
        std::cout << "changed through secondOwner, seen through bob: ";
        bob->PrintBrief();
        ShowByReference(*secondOwner);
        ShowByPointer(bob.get());
        std::cout << "-- leaving block --\n";
    }
    std::cout << "after block:     bob.use_count() = " << bob.use_count() << "\n";

    std::cout << "\n=== 6. weak_ptr: player withdraws, match notices it ===\n";
    auto carol = std::make_shared<Player>("Carol");
    std::weak_ptr<Player> carolWatcher = carol;
    Match carolMatch(carol, bob);
    if (const auto locked = carolWatcher.lock())
    {
        std::cout << "lock(): Carol is alive, use_count while locked = " << carol.use_count() << "\n";
    }
    std::cout << "Carol withdraws from the tournament (last owner resets):\n";
    carol.reset();
    if (const auto locked = carolWatcher.lock())
    {
        locked->PrintBrief();
    }
    else
    {
        std::cout << "lock(): empty pointer - Carol no longer exists, expired=" << carolWatcher.expired() << "\n";
    }
    carolMatch.Start();
    carolMatch.PrintState();

    std::cout << "\n=== 7. Dynamic array of objects: unique_ptr<Player[]> ===\n";
    {
        auto playersArr = std::make_unique<Player[]>(2);
        playersArr[0].PrintBrief();
        playersArr[1].PrintBrief();
        std::cout << "-- leaving block --\n";
    }

    std::cout << "\n=== 8. Array of dynamic objects: unique_ptr<unique_ptr<Player>[]> ===\n";
    {
        auto pDynArr = std::make_unique<std::unique_ptr<Player>[]>(2);
        pDynArr[0]   = std::make_unique<Player>("Dave");
        pDynArr[1]   = std::make_unique<Player>("Eve");
        pDynArr[0]->PrintBrief();
        pDynArr[1]->PrintBrief();
        std::cout << "-- leaving block --\n";
    }

    std::cout << "\n=== End of main: remaining objects are destroyed in reverse order ===\n";
    return 0;
}
