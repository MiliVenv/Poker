#pragma once
#include "Deck.h"
#include "HandEvaluator.h"
#include <iostream>
#include <conio.h>

class PokerGame {
private:
    Deck* table;
    Deck::Card* p1Cards;
    Deck::Card* p2Cards;
    int p1Points;
    int p2Points;
    const int winPoints;

    void ShowHand(Deck::Card* hand, const std::string& label) {
        std::cout << label << ":\n";
        for (int i = 0; i < 5; i++) {
            std::cout << hand[i].AsString() << "  ";
        }
        std::cout << std::endl;
    }

    void ShowRoundResult() {
        Evaluator::Result r1 = Evaluator::Evaluate(p1Cards);
        Evaluator::Result r2 = Evaluator::Evaluate(p2Cards);

        std::cout << "\nFirst: " << Evaluator::ComboName(r1.combo) << std::endl;
        std::cout << "Second: " << Evaluator::ComboName(r2.combo) << std::endl;

        if (Evaluator::Compare(p1Cards, p2Cards)) {
            std::cout << "\nFirst player wins.\n";
            p1Points++;
        }
        else {
            std::cout << "\nSecond player wins.\n";
            p2Points++;
        }

        std::cout << "Score: " << p1Points << " : " << p2Points << "\n";
    }

    void AnyKey() {
        std::cout << "\nPress any key...";
        _getch();
    }

public:
    PokerGame() : table(nullptr), p1Cards(nullptr), p2Cards(nullptr),
        p1Points(0), p2Points(0), winPoints(3) {
    }

    void Run() {
        std::cout << "Poker, 36 cards (6 to Ace)\n";
        std::cout << "First to " << winPoints << " wins.\n\n";

        while (p1Points < winPoints && p2Points < winPoints) {
            PlayRound();
        }

        std::cout << "\nGame over.\n";
        if (p1Points > p2Points)
            std::cout << "First player wins!\n";
        else
            std::cout << "Second player wins!\n";

        std::cout << "Final score: " << p1Points << " : " << p2Points << "\n";
    }

    void PlayRound() {
        system("cls");

        int roundNum = p1Points + p2Points + 1;
        std::cout << "Round " << roundNum << "\n";
        std::cout << "Score: " << p1Points << " : " << p2Points << "\n\n";

        table = new Deck();
        table->Mix();

        std::cout << "Deck:\n";
        table->Show();

        p1Cards = table->GiveCards();
        p2Cards = table->GiveCards();

        ShowHand(p1Cards, "First player");
        std::cout << std::endl;
        ShowHand(p2Cards, "Second player");

        ShowRoundResult();

        delete[] p1Cards;
        delete[] p2Cards;
        delete table;

        if (p1Points < winPoints && p2Points < winPoints) {
            AnyKey();
        }
    }
};