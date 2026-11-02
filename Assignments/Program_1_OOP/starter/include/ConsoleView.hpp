#pragma once
#include <string>
#include "Blackjack.hpp"
#include "GameView.hpp"

class ConsoleView : public GameView {
public:
  explicit ConsoleView(Blackjack& game) : game_(game) {}
  void run() override;

private:
  bool readLine(const std::string& prompt, std::string& line) const;
  void showTable() const;
  void showResult() const;
  bool bettingStep();      // false = quit / input closed
  bool playerStep();
  bool roundOverStep();

  Blackjack& game_;
};
