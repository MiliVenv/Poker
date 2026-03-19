#pragma once
#include "Deck.h"
#include <vector>
#include <algorithm>

class Evaluator {
public:
    enum Combo {
        High,
        Pair,
        TwoPairs,
        Triple,
        Street,
        Color,
        FullH,
        Quad,
        StreetColor,
        RoyalStreetColor
    };

    struct Result {
        Combo combo;
        std::vector<int> main;
        std::vector<int> extra;
    };

    static Result Evaluate(Deck::Card* hand, int n = 5) {
        std::vector<Deck::Card> h(hand, hand + n);

        std::sort(h.begin(), h.end(), [](const Deck::Card& a, const Deck::Card& b) {
            return a.rank > b.rank;
        });

        bool flush  = IsFlush(h);
        bool street = IsStraight(h);
        std::vector<int> cnt = CountRanks(h);

        if (flush && street) {
            if (h[0].rank == Deck::rA && h[4].rank == Deck::r10)
                return Make(RoyalStreetColor, StraightIdx(h), {});
            return Make(StreetColor, StraightIdx(h), {});
        }

        int quad = FindN(cnt, 4);
        if (quad != -1) {
            std::vector<int> qc = { quad, quad, quad, quad };
            return Make(Quad, qc, { HighExcept(h, quad) });
        }

        int triple = FindN(cnt, 3);
        int pair1  = FindN(cnt, 2);
        if (triple != -1 && pair1 != -1) {
            std::vector<int> fh;
            for (int i = 0; i < 3; i++) fh.push_back(triple);
            for (int i = 0; i < 2; i++) fh.push_back(pair1);
            return Make(FullH, fh, {});
        }

        if (flush) {
            std::vector<int> fc;
            for (auto& c : h) fc.push_back((int)c.rank);
            return Make(Color, fc, {});
        }

        if (street)
            return Make(Street, StraightIdx(h), {});

        if (triple != -1) {
            std::vector<int> tc(3, triple);
            return Make(Triple, tc, Kickers(h, { triple }, 2));
        }

        std::vector<int> pairs = GetPairs(cnt);
        if (pairs.size() == 2) {
            std::vector<int> pc;
            for (int p : pairs) { pc.push_back(p); pc.push_back(p); }
            std::sort(pc.begin(), pc.end(), std::greater<int>());
            return Make(TwoPairs, pc, Kickers(h, pairs, 1));
        }

        if (pairs.size() == 1) {
            std::vector<int> pc(2, pairs[0]);
            return Make(Pair, pc, Kickers(h, pairs, 3));
        }

        std::vector<int> hc;
        for (auto& c : h) hc.push_back((int)c.rank);
        return Make(High, {}, hc);
    }

    static bool Compare(Deck::Card* h1, Deck::Card* h2) {
        Result r1 = Evaluate(h1);
        Result r2 = Evaluate(h2);

        if (r1.combo != r2.combo)
            return (int)r1.combo > (int)r2.combo;

        for (int i = 0; i < (int)r1.main.size() && i < (int)r2.main.size(); i++) {
            if (r1.main[i] != r2.main[i])
                return r1.main[i] > r2.main[i];
        }

        for (int i = 0; i < (int)r1.extra.size() && i < (int)r2.extra.size(); i++) {
            if (r1.extra[i] != r2.extra[i])
                return r1.extra[i] > r2.extra[i];
        }

        return true;
    }

    static std::string ComboName(Combo c) {
        switch (c) {
        case High:            return "High Card";
        case Pair:            return "One Pair";
        case TwoPairs:        return "Two Pairs";
        case Triple:          return "Three of a Kind";
        case Street:          return "Straight";
        case Color:           return "Flush";
        case FullH:           return "Full House";
        case Quad:            return "Four of a Kind";
        case StreetColor:     return "Straight Flush";
        case RoyalStreetColor:return "Royal Flush";
        default:              return "?";
        }
    }

private:
    static bool IsFlush(const std::vector<Deck::Card>& h) {
        for (int i = 1; i < (int)h.size(); i++)
            if (h[i].suit != h[0].suit) return false;
        return true;
    }

    static bool IsStraight(const std::vector<Deck::Card>& h) {
        for (int i = 0; i < (int)h.size() - 1; i++) {
            if ((int)h[i].rank != (int)h[i + 1].rank + 1)
                return false;
        }
        return true;
    }

    static std::vector<int> CountRanks(const std::vector<Deck::Card>& h) {
        std::vector<int> cnt(9, 0);
        for (auto& c : h) cnt[(int)c.rank]++;
        return cnt;
    }

    static int FindN(const std::vector<int>& cnt, int n) {
        for (int i = 8; i >= 0; i--)
            if (cnt[i] == n) return i;
        return -1;
    }

    static std::vector<int> GetPairs(const std::vector<int>& cnt) {
        std::vector<int> res;
        for (int i = 8; i >= 0; i--)
            if (cnt[i] == 2) res.push_back(i);
        return res;
    }

    static std::vector<int> StraightIdx(const std::vector<Deck::Card>& h) {
        std::vector<int> idx;
        for (auto& c : h) idx.push_back((int)c.rank);
        return idx;
    }

    static std::vector<int> Kickers(const std::vector<Deck::Card>& h,
        const std::vector<int>& skip, int count) {
        std::vector<int> res;
        for (auto& c : h) {
            int v = (int)c.rank;
            if (std::find(skip.begin(), skip.end(), v) == skip.end()) {
                res.push_back(v);
                if ((int)res.size() == count) break;
            }
        }
        return res;
    }

    static int HighExcept(const std::vector<Deck::Card>& h, int skip) {
        for (auto& c : h)
            if ((int)c.rank != skip) return (int)c.rank;
        return -1;
    }

    static Result Make(Combo c, const std::vector<int>& m, const std::vector<int>& e) {
        Result r;
        r.combo = c;
        r.main  = m;
        r.extra = e;
        return r;
    }
};
