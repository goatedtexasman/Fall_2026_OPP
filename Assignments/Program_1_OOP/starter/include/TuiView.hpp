#pragma once
#include <string>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include "Blackjack.hpp"
#include "GameView.hpp"

class TuiView : public GameView {
public:
  explicit TuiView(Blackjack& game) : game_(game) {}
  void run() override;

private:
  ftxui::Element render() const;
  ftxui::Element handRow(const Hand& h, bool hideSecond) const;
  bool onEvent(const ftxui::Event& e, ftxui::ScreenInteractive& screen);
  void clampBet();

  Blackjack& game_;
  int selectedBet_ = 10;      // UI state only: what the player is dialing in
  std::string message_;       // UI state only: "Bet must be..." style errors
};
