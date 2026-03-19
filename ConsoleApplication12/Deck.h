#pragma once
#include <iostream>

class Deck {
public:
    enum CardRank {
        r6, r7, r8, r9, r10, rJ, rQ, rK, rA
    };

    enum CardSuit {
        Heart, Diamond, Club, Spade
    };

    struct Card {
        CardRank rank;
        CardSuit suit;

        std::string AsString() {
            std::string s;

            switch (rank) {
            case r6:  s += "6";  break;
            case r7:  s += "7";  break;
            case r8:  s += "8";  break;
            case r9:  s += "9";  break;
            case r10: s += "10"; break;
            case rJ:  s += "J";  break;
            case rQ:  s += "Q";  break;
            case rK:  s += "K";  break;
            case rA:  s += "A";  break;
            }

            switch (suit) {
            case Heart:   s += (char)3; break;
            case Diamond: s += (char)4; break;
            case Club:    s += (char)5; break;
            case Spade:   s += (char)6; break;
            }

            return s;
        }
    };

private:
    Card* cards;
    int top;

public:
    Deck() {
        cards = new Card[36];
        top = 0;
        int idx = 0;
        for (int r = 0; r < 9; r++) {
            for (int s = 0; s < 4; s++) {
                cards[idx].rank = (CardRank)r;
                cards[idx].suit = (CardSuit)s;
                idx++;
            }
        }
    }

    ~Deck() {
        delete[] cards;
    }

    void Mix() {
        srand(time(NULL));
        for (int i = 0; i < 36; i++) {
            int j = rand() % 36;
            Card tmp = cards[i];
            cards[i] = cards[j];
            cards[j] = tmp;
        }
        top = 0;
    }

    void Show() {
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 9; col++) {
                std::cout << cards[row * 9 + col].AsString() << "\t";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    Card* GiveCards() {
        Card* hand = new Card[5];
        for (int i = 0; i < 5; i++) {
            hand[i] = cards[top + i];
        }
        top += 5;
        return hand;
    }
};