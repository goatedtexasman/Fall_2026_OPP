#include "Hand.hpp"
#include <algorithm>
#include <stdexcept>

void Hand::addCard(const Card& c) { cards_.push_back(c); }
void Hand::clear() { cards_.clear(); }
int Hand::size() const { return static_cast<int>(cards_.size()); }

const Card& Hand::at(int i) const {
  if (i < 0 || i >= size()) throw std::out_of_range("Hand::at: index out of range");
  return cards_[static_cast<size_t>(i)];
}

int Hand::total(bool& soft) const {
  int sum = 0, aces = 0;
  for (const Card& c : cards_) {
    int rank = c.getValue() % 13;            // Ace = 0, 2 = 1, ..., 10 = 9, J/Q/K = 10..12
    if (rank == 0) { sum += 11; ++aces; }
    else           { sum += std::min(rank + 1, 10); }
  }
  while (sum > 21 && aces > 0) { sum -= 10; --aces; }   // demote aces 11 -> 1
  soft = (aces > 0);                                     // an ace still counts as 11
  return sum;
}

int Hand::value() const  { bool s; return total(s); }
bool Hand::isSoft() const { bool s; total(s); return s; }
bool Hand::isBust() const { return value() > 21; }
bool Hand::isNatural() const { return size() == 2 && value() == 21; }
