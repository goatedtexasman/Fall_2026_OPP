#include "TuiView.hpp"
#include <algorithm>
#include <ftxui/component/component.hpp>

using namespace ftxui;

namespace {
constexpr int kCardW = 7;
constexpr int kCardH = 5;

Element cardElement(const Card& c) {
  std::string suit = c.suitSymbol();
  bool red = (suit == "\xE2\x99\xA5" || suit == "\xE2\x99\xA6");   // ♥ ♦
  Element face = vbox({text(c.rankSymbol()), text(suit)}) | hcenter | vcenter;
  return face | size(WIDTH, EQUAL, kCardW) | size(HEIGHT, EQUAL, kCardH) | border |
         color(red ? Color::Red : Color::White);
}

Element hiddenCard() {
  Element back = vbox({text("\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91"),
                       text("\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91"),
                       text("\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91\xE2\x96\x91")}) |
                 hcenter | vcenter;
  return back | size(WIDTH, EQUAL, kCardW) | size(HEIGHT, EQUAL, kCardH) | border |
         color(Color::Blue);
}

std::string totalText(const Hand& h) {
  int v = Blackjack::handValue(h);
  std::string s = std::to_string(v);
  if (v > 21) return s + " (BUST)";
  if (Blackjack::isSoft(h)) s += " (soft)";
  return s;
}
}  // namespace

void TuiView::clampBet() {
  selectedBet_ = std::max(1, std::min(selectedBet_, std::max(1, game_.chips())));
}

Element TuiView::handRow(const Hand& h, bool hideSecond) const {
  Elements cards;
  for (int i = 0; i < h.size(); ++i)
    cards.push_back((i == 1 && hideSecond) ? hiddenCard() : cardElement(h.at(i)));
  if (cards.empty()) cards.push_back(text(" ") | size(HEIGHT, EQUAL, kCardH));
  return hbox(std::move(cards));
}

Element TuiView::render() const {
  Phase ph = game_.phase();
  bool showCards = (ph != Phase::Betting);
  bool hidden = game_.dealerHoleHidden();

  int bet = (ph == Phase::Betting) ? selectedBet_ : game_.bet();
  std::string dealerTotal = !showCards ? "" : (hidden ? "Total: ?" : "Total: " + totalText(game_.dealerHand()));
  std::string playerTotal = !showCards ? "" : "Total: " + totalText(game_.playerHand());

  std::string status, keys;
  switch (ph) {
    case Phase::Betting:
      status = message_.empty() ? "Place your bet." : message_;
      keys = "Up/Down: bet +/-1   Left/Right: +/-10   a: all-in   Enter: deal   q: quit";
      break;
    case Phase::PlayerTurn:
      status = "Your move.";
      keys = "h: hit   s: stand   q: quit";
      break;
    case Phase::RoundOver: {
      int net = game_.lastNet();
      status = Blackjack::outcomeName(game_.outcome()) + "  (" + (net > 0 ? "+" : "") + std::to_string(net) + ")";
      keys = "Enter: next round   q: quit";
      break;
    }
    case Phase::GameOver:
      status = "Out of chips. Game over!";
      keys = "q: quit";
      break;
  }

  return vbox({
             text(" BLACKJACK ") | bold | hcenter,
             separator(),
             hbox({text("Chips: " + std::to_string(game_.chips())) | bold,
                   filler(),
                   text("Bet: " + std::to_string(bet)) | bold}),
             separator(),
             text("Dealer  " + dealerTotal) | bold,
             handRow(game_.dealerHand(), hidden) | (showCards ? nothing : size(HEIGHT, EQUAL, kCardH)),
             text(""),
             text("Player  " + playerTotal) | bold,
             handRow(game_.playerHand(), false) | (showCards ? nothing : size(HEIGHT, EQUAL, kCardH)),
             separator(),
             text(status) | bold | color(Color::Yellow),
             text(keys) | dim,
         }) |
         border | size(WIDTH, GREATER_THAN, 60);
}

bool TuiView::onEvent(const Event& e, ScreenInteractive& screen) {
  if (e == Event::Character('q')) { screen.ExitLoopClosure()(); return true; }

  switch (game_.phase()) {
    case Phase::Betting:
      if (e == Event::ArrowUp)         ++selectedBet_;
      else if (e == Event::ArrowDown)  --selectedBet_;
      else if (e == Event::ArrowRight) selectedBet_ += 10;
      else if (e == Event::ArrowLeft)  selectedBet_ -= 10;
      else if (e == Event::Character('a')) selectedBet_ = game_.chips();
      else if (e == Event::Return) {
        message_ = game_.startRound(selectedBet_) ? "" : "Bet must be between 1 and " + std::to_string(game_.chips()) + ".";
        return true;
      } else return false;
      clampBet();
      return true;
    case Phase::PlayerTurn:
      if (e == Event::Character('h')) { game_.hit();   return true; }
      if (e == Event::Character('s')) { game_.stand(); return true; }
      return false;
    case Phase::RoundOver:
      if (e == Event::Return) { game_.nextRound(); clampBet(); return true; }
      return false;
    case Phase::GameOver:
      return false;
  }
  return false;
}

void TuiView::run() {
  auto screen = ScreenInteractive::Fullscreen();
  auto renderer = Renderer([&] { return render(); });
  auto component = CatchEvent(renderer, [&](Event e) { return onEvent(e, screen); });
  screen.Loop(component);
}
