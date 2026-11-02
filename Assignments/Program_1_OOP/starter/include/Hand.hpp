#pragma once
#include <vector>
#include "Card.hpp"

// A hand HAS cards (composition). It knows how to value itself for blackjack.
class Hand {
public:
  void addCard(const Card& c);
  void clear();
  int size() const;
  const Card& at(int i) const;      // throws std::out_of_range on a bad index

  int value() const;                // best total: aces are 11 unless that busts
  bool isSoft() const;              // true if an ace is still being counted as 11
  bool isBust() const;              // value() > 21
  bool isNatural() const;           // exactly two cards totaling 21

private:
  int total(bool& soft) const;
  std::vector<Card> cards_;
};
