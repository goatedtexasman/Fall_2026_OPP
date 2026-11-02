#pragma once
#include <optional>
#include <string>
#include "Deck.hpp"
#include "Hand.hpp"

// Rules + state only. No iostream, no FTXUI, no printing, no reading.
enum class Phase   { Betting, PlayerTurn, RoundOver, GameOver };
enum class Outcome { None, PlayerBlackjack, PlayerWin, DealerWin, Push,
                     PlayerBust, DealerBust };

class Blackjack {
public:
  explicit Blackjack(int startingChips = 100);

  bool startRound(int bet);   // Betting -> PlayerTurn (or RoundOver on a natural)
  bool hit();                 // PlayerTurn only; may bust -> RoundOver
  bool stand();               // PlayerTurn only; dealer plays, settles -> RoundOver
  bool nextRound();           // RoundOver -> Betting (or GameOver)

  Phase phase() const;
  int chips() const;
  int bet() const;
  int lastNet() const;                // chips won (+) or lost (-) in the last round
  const Hand& playerHand() const;
  const Hand& dealerHand() const;
  bool dealerHoleHidden() const;      // the views must respect this!
  Outcome outcome() const;

  // For tests: the next round uses this (stacked) deck instead of a shuffled one.
  void setNextDeck(const Deck& d);

  static int handValue(const Hand& h);   // pure functions: easy to test
  static bool isSoft(const Hand& h);
  static std::string outcomeName(Outcome o);

private:
  Card drawCard();
  void dealOpeningCards();
  void settleNaturals();
  void playDealer();
  void finishRound(Outcome o);

  Deck deck_;
  std::optional<Deck> nextDeck_;
  Hand player_;
  Hand dealer_;
  Phase phase_;
  Outcome outcome_ = Outcome::None;
  int chips_;
  int bet_ = 0;
  int net_ = 0;
  bool holeHidden_ = false;
};
