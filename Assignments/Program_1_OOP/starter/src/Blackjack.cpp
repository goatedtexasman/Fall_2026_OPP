#include "Blackjack.hpp"

namespace {
Deck freshShuffledDeck() {
  Deck d;
  d.shuffle();
  return d;
}
}  // namespace

Blackjack::Blackjack(int startingChips)
    : phase_(startingChips > 0 ? Phase::Betting : Phase::GameOver),
      chips_(startingChips) {}

Card Blackjack::drawCard() { return deck_.deal(); }

bool Blackjack::startRound(int bet) {
  if (phase_ != Phase::Betting) return false;
  if (bet < 1 || bet > chips_) return false;

  chips_ -= bet;
  bet_ = bet;
  net_ = 0;
  outcome_ = Outcome::None;

  if (nextDeck_) { deck_ = *nextDeck_; nextDeck_.reset(); }
  else           { deck_ = freshShuffledDeck(); }

  dealOpeningCards();
  phase_ = Phase::PlayerTurn;
  holeHidden_ = true;
  settleNaturals();
  return true;
}

void Blackjack::dealOpeningCards() {
  player_.clear();
  dealer_.clear();
  player_.addCard(drawCard());   // player, dealer, player, dealer (hole)
  dealer_.addCard(drawCard());
  player_.addCard(drawCard());
  dealer_.addCard(drawCard());
}

void Blackjack::settleNaturals() {
  bool pn = player_.isNatural();
  bool dn = dealer_.isNatural();
  if (!pn && !dn) return;                       // play continues
  if (pn && dn)  finishRound(Outcome::Push);
  else if (pn)   finishRound(Outcome::PlayerBlackjack);
  else           finishRound(Outcome::DealerWin);
}

bool Blackjack::hit() {
  if (phase_ != Phase::PlayerTurn) return false;
  player_.addCard(drawCard());
  if (player_.isBust()) finishRound(Outcome::PlayerBust);
  return true;
}

bool Blackjack::stand() {
  if (phase_ != Phase::PlayerTurn) return false;
  playDealer();
  int p = player_.value();
  int d = dealer_.value();
  if (d > 21)      finishRound(Outcome::DealerBust);
  else if (p > d)  finishRound(Outcome::PlayerWin);
  else if (p < d)  finishRound(Outcome::DealerWin);
  else             finishRound(Outcome::Push);
  return true;
}

void Blackjack::playDealer() {
  holeHidden_ = false;
  while (dealer_.value() < 17) dealer_.addCard(drawCard());   // stands on any 17, soft too
}

void Blackjack::finishRound(Outcome o) {
  outcome_ = o;
  holeHidden_ = false;
  switch (o) {
    case Outcome::PlayerBlackjack: net_ = bet_ * 3 / 2; chips_ += bet_ + net_; break;
    case Outcome::PlayerWin:
    case Outcome::DealerBust:      net_ = bet_;         chips_ += 2 * bet_;    break;
    case Outcome::Push:            net_ = 0;            chips_ += bet_;        break;
    case Outcome::DealerWin:
    case Outcome::PlayerBust:      net_ = -bet_;                               break;
    case Outcome::None:                                                        break;
  }
  phase_ = Phase::RoundOver;
}

bool Blackjack::nextRound() {
  if (phase_ != Phase::RoundOver) return false;
  phase_ = (chips_ > 0) ? Phase::Betting : Phase::GameOver;
  return true;
}

Phase Blackjack::phase() const { return phase_; }
int Blackjack::chips() const { return chips_; }
int Blackjack::bet() const { return bet_; }
int Blackjack::lastNet() const { return net_; }
const Hand& Blackjack::playerHand() const { return player_; }
const Hand& Blackjack::dealerHand() const { return dealer_; }
bool Blackjack::dealerHoleHidden() const { return holeHidden_; }
Outcome Blackjack::outcome() const { return outcome_; }
void Blackjack::setNextDeck(const Deck& d) { nextDeck_ = d; }

int Blackjack::handValue(const Hand& h) { return h.value(); }
bool Blackjack::isSoft(const Hand& h) { return h.isSoft(); }

std::string Blackjack::outcomeName(Outcome o) {
  switch (o) {
    case Outcome::PlayerBlackjack: return "BLACKJACK! Pays 3:2";
    case Outcome::PlayerWin:       return "You win!";
    case Outcome::DealerWin:       return "Dealer wins.";
    case Outcome::Push:            return "Push. Bet returned.";
    case Outcome::PlayerBust:      return "Bust! You lose.";
    case Outcome::DealerBust:      return "Dealer busts! You win!";
    case Outcome::None:            return "";
  }
  return "";
}
