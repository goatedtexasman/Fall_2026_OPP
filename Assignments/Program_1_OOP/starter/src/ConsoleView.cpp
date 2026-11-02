#include "ConsoleView.hpp"
#include <cctype>
#include <iostream>
#include <sstream>

namespace {
char firstChar(const std::string& s) {
  for (char c : s)
    if (!std::isspace(static_cast<unsigned char>(c)))
      return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return '\0';
}

bool parseInt(const std::string& s, int& out) {
  std::istringstream in(s);
  long long v = 0;
  if (!(in >> v)) return false;
  in >> std::ws;
  if (!in.eof()) return false;                  // trailing garbage like "5x"
  if (v < -1000000000LL || v > 1000000000LL) return false;
  out = static_cast<int>(v);
  return true;
}

std::string totalText(const Hand& h) {
  return std::to_string(Blackjack::handValue(h)) + (Blackjack::isSoft(h) ? " soft" : "");
}
}  // namespace

bool ConsoleView::readLine(const std::string& prompt, std::string& line) const {
  std::cout << prompt << std::flush;
  return static_cast<bool>(std::getline(std::cin, line));   // false on EOF: no infinite loops
}

void ConsoleView::showTable() const {
  const Hand& d = game_.dealerHand();
  const Hand& p = game_.playerHand();
  std::cout << "\nDealer: ";
  for (int i = 0; i < d.size(); ++i)
    std::cout << ((i == 1 && game_.dealerHoleHidden()) ? "??" : d.at(i).toString()) << ' ';
  if (!game_.dealerHoleHidden()) std::cout << "(" << totalText(d) << ")";
  std::cout << "\nPlayer: ";
  for (int i = 0; i < p.size(); ++i) std::cout << p.at(i).toString() << ' ';
  std::cout << "(" << totalText(p) << ")\n";
}

void ConsoleView::showResult() const {
  int net = game_.lastNet();
  std::cout << Blackjack::outcomeName(game_.outcome()) << "  ("
            << (net > 0 ? "+" : "") << net << ")   Chips: " << game_.chips() << "\n";
}

bool ConsoleView::bettingStep() {
  std::string line;
  if (!readLine("\nChips: " + std::to_string(game_.chips()) +
                "   Bet (1-" + std::to_string(game_.chips()) + ", q to quit): ", line))
    return false;
  if (firstChar(line) == 'q') return false;
  int bet = 0;
  if (!parseInt(line, bet)) { std::cout << "Please enter a whole number.\n"; return true; }
  if (!game_.startRound(bet)) {
    std::cout << "Bet must be between 1 and " << game_.chips() << ".\n";
    return true;
  }
  showTable();
  return true;
}

bool ConsoleView::playerStep() {
  std::string line;
  if (!readLine("[h]it or [s]tand (q to quit): ", line)) return false;
  char c = firstChar(line);
  if (c == 'q') return false;
  if (c == 'h')      game_.hit();
  else if (c == 's') game_.stand();
  else { std::cout << "Type h, s, or q.\n"; return true; }
  showTable();
  return true;
}

bool ConsoleView::roundOverStep() {
  showResult();
  std::string line;
  if (!readLine("Press Enter to continue (q to quit): ", line)) return false;
  if (firstChar(line) == 'q') return false;
  game_.nextRound();
  return true;
}

void ConsoleView::run() {
  std::cout << "=== BLACKJACK ===  (dealer stands on all 17s, natural pays 3:2)\n";
  bool running = true;
  while (running) {
    switch (game_.phase()) {
      case Phase::Betting:    running = bettingStep();   break;
      case Phase::PlayerTurn: running = playerStep();    break;
      case Phase::RoundOver:  running = roundOverStep(); break;
      case Phase::GameOver:
        std::cout << "\nYou're out of chips. Game over!\n";
        running = false;
        break;
    }
  }
}
