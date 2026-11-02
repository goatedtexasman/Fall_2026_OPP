#include "Tests.hpp"
#include <iostream>
#include <stdexcept>
#include "Blackjack.hpp"

namespace {
// Card::getValue() = suit*13 + rank, with Ace = 0.
enum Rank { ACE = 0, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING };
Card card(int rank, int suit = 0) { return Card(suit * 13 + rank); }

int failures = 0;
void check(const std::string& name, bool ok) {
  std::cout << (ok ? "PASS: " : "FAIL: ") << name << "\n";
  if (!ok) ++failures;
}

Hand handOf(std::initializer_list<Card> cards) {
  Hand h;
  for (const Card& c : cards) h.addCard(c);
  return h;
}

void testHandValues() {
  Hand h = handOf({card(ACE), card(KING)});
  check("A+K = 21", h.value() == 21);
  check("A+K is a natural", h.isNatural());
  h = handOf({card(ACE), card(SIX)});
  check("A+6 = 17 soft", h.value() == 17 && h.isSoft());
  h = handOf({card(ACE), card(SIX), card(TEN)});
  check("A+6+10 = 17 hard", h.value() == 17 && !h.isSoft());
  h = handOf({card(ACE), card(ACE, 1), card(NINE)});
  check("A+A+9 = 21", h.value() == 21);
  h = handOf({card(KING), card(QUEEN), card(FIVE)});
  check("K+Q+5 busts", h.value() == 25 && h.isBust());
  h = handOf({card(TEN), card(KING), card(ACE)});
  check("10+K+A is 21 but not a natural", h.value() == 21 && !h.isNatural());
  bool threw = false;
  try { h.at(5); } catch (const std::out_of_range&) { threw = true; }
  check("Hand::at throws out_of_range", threw);
}

void testDealerRules() {
  Blackjack g;  // player K,8 = 18; dealer A,6 = soft 17 -> must stand
  g.setNextDeck(Deck({card(KING), card(ACE), card(EIGHT), card(SIX), card(FIVE)}));
  g.startRound(10);
  g.stand();
  check("dealer stands on soft 17", g.dealerHand().size() == 2 && g.outcome() == Outcome::PlayerWin);

  Blackjack h;  // dealer 10,6 = 16 -> must hit, draws 5 -> 21
  h.setNextDeck(Deck({card(KING), card(TEN), card(EIGHT), card(SIX), card(FIVE)}));
  h.startRound(10);
  h.stand();
  check("dealer hits on 16", h.dealerHand().size() == 3 && h.outcome() == Outcome::DealerWin);

  Blackjack b;  // dealer 16 hits a King -> bust
  b.setNextDeck(Deck({card(KING), card(TEN), card(EIGHT), card(SIX), card(KING, 1)}));
  b.startRound(10);
  b.stand();
  check("dealer bust pays 1:1", b.outcome() == Outcome::DealerBust && b.chips() == 110);

  Blackjack t;  // 18 vs 18
  t.setNextDeck(Deck({card(KING), card(KING, 1), card(EIGHT), card(EIGHT, 1)}));
  t.startRound(10);
  t.stand();
  check("tie is a push", t.outcome() == Outcome::Push && t.chips() == 100);
}

void testNaturals() {
  Blackjack g;
  g.setNextDeck(Deck({card(ACE), card(NINE), card(KING), card(EIGHT)}));
  g.startRound(10);
  check("natural pays 3:2 (bet 10 -> +15)",
        g.outcome() == Outcome::PlayerBlackjack && g.chips() == 115 && g.lastNet() == 15);
  check("natural ends the round immediately", g.phase() == Phase::RoundOver);

  Blackjack p;
  p.setNextDeck(Deck({card(ACE), card(ACE, 1), card(KING), card(KING, 1)}));
  p.startRound(10);
  check("natural vs dealer natural pushes", p.outcome() == Outcome::Push && p.chips() == 100);

  Blackjack d;
  d.setNextDeck(Deck({card(TEN), card(ACE), card(NINE), card(KING)}));
  d.startRound(10);
  check("dealer natural only: player loses", d.outcome() == Outcome::DealerWin && d.chips() == 90);

  Blackjack odd;  // 3:2 uses integer division: bet 5 -> +7
  odd.setNextDeck(Deck({card(ACE), card(NINE), card(KING), card(EIGHT)}));
  odd.startRound(5);
  check("natural with odd bet uses integer division", odd.lastNet() == 7 && odd.chips() == 107);
}

void testPlayerTurn() {
  Blackjack g;
  g.setNextDeck(Deck({card(KING), card(SEVEN), card(QUEEN), card(EIGHT), card(FIVE)}));
  g.startRound(10);
  check("hole card hidden during player turn", g.dealerHoleHidden());
  g.hit();
  check("player bust loses the bet",
        g.outcome() == Outcome::PlayerBust && g.chips() == 90 && !g.dealerHoleHidden());
  check("hit after round over returns false", !g.hit());
  check("stand after round over returns false", !g.stand());
}

void testPhases() {
  Blackjack g;
  check("hit() during Betting returns false", !g.hit());
  check("hit() during Betting changes nothing",
        g.phase() == Phase::Betting && g.chips() == 100 && g.playerHand().size() == 0);
  check("stand() during Betting returns false", !g.stand());
  check("nextRound() during Betting returns false", !g.nextRound());
  check("bet of 0 rejected", !g.startRound(0));
  check("negative bet rejected", !g.startRound(-5));
  check("bet over chips rejected", !g.startRound(101));
  check("rejected bets change nothing", g.phase() == Phase::Betting && g.chips() == 100);
  check("startRound(all chips) accepted", g.startRound(100));
  check("startRound during PlayerTurn/RoundOver returns false", !g.startRound(1));
}

void testGameOver() {
  Blackjack g(10);
  g.setNextDeck(Deck({card(TEN), card(ACE), card(NINE), card(KING)}));
  g.startRound(10);
  check("0 chips: round over", g.chips() == 0 && g.phase() == Phase::RoundOver);
  g.nextRound();
  check("0 chips: game over", g.phase() == Phase::GameOver);

  Blackjack w(10);
  w.setNextDeck(Deck({card(ACE), card(NINE), card(KING), card(EIGHT)}));
  w.startRound(10);
  w.nextRound();
  check("nextRound with chips goes to Betting", w.phase() == Phase::Betting);
}
}  // namespace

int runTests() {
  failures = 0;
  testHandValues();
  testDealerRules();
  testNaturals();
  testPlayerTurn();
  testPhases();
  testGameOver();
  std::cout << (failures == 0 ? "\nAll tests passed.\n" : "\nSome tests FAILED.\n");
  return failures == 0 ? 0 : 1;
}
