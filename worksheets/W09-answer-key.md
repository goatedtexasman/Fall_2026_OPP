# W09 Answer Key — Designing with Objects

**Kayden Conner**

**1.**\
a. composition\
b. association\
c. aggregation\
d. dependency\
e. composition\
f. inheritance\
g. composition\
h. aggregation

**2.** Ask: "If A is destroyed, do the Bs die with it?" (Can a B exist without this A?) Department and Professor: no, professors exist on their own and can move to another department or outlive a closed one, so it's aggregation.

**3.** Prints `20 16`. Stretch assumed that setting the height wouldn't change the width, which is true for any Rectangle. Square breaks that promise, so it can't safely substitute for a Rectangle (an LSP violation). The fault is the `Square : Rectangle` design, not Stretch.

**4.**\
a. USE HAS-A: `Engine engine_;`\
b. USE HAS-A: `vector<int> items_;`\
c. IS-A OK\
d. USE HAS-A: `vector<Card> cards_;` (both hold cards; they don't need to be related)\
e. IS-A OK\
f. USE HAS-A: Person has a role member (e.g. `unique_ptr<Role> role_;`), so the role can change\
Rule of thumb: "prefer composition over inheritance."

**5.**

1. Game, Player, RoundResult (`lastRound`), and Card (`lastRound.card1` / `card2`).
2. `status = game.getPlayer1().getName() + " wins the round!";`
3. A game-rules job. A `--text` console view would have to copy the same who-won logic, so the two could drift apart.
4. Two (player 1's box and the copied player 2 box).

**6.** 8, 3, 8

```cpp
FixedDice dice({6});
Combat combat(dice);
assert(combat.Damage(2) == 8);
```

1. The BEFORE version calls `rand()` inside Damage, so you can't control the roll; the test would pass only sometimes.
2. The part that lets you fix the randomness for testing (e.g. a seeded random generator or a deck that can be loaded in a fixed order).
3. Association (Combat knows a Dice it doesn't own). The dice must outlive the combat.

**7.**\
HouseRule: hit, hit, stand\
Cautious: hit, stand, stand\
Reckless: hit, hit, hit

**8.**

1. Change behavior at run time: the nervous dealer can just call `SetStrategy` mid-game. An object can't change its own subclass.
2. Combine independent choices: with 3 hit styles and 3 betting styles, subclassing needs 9 classes (3 × 3). Strategy needs 3 + 3 classes, and Dealer holds one of each.

**9.**

1. `nullptr`. The party gets a null pointer, and `member->Attack()` crashes (undefined behavior). Better: throw an exception (e.g. `invalid_argument("unknown kind: bard")`), or check for `nullptr` and skip the line with an error message.
2. Write the Bard class, and add one entry to the registry. The loading loop does not change.
3. Open/Closed: new types are added in one place, and the rest of the program only sees Character, so working code isn't edited.
4. W06: returning a Character by value would slice off the derived part (and an abstract Character can't be returned by value). W08: `unique_ptr` makes ownership clear and deletes it automatically; a raw `Character*` could leak.

**10.** `[log] Rhea=10 [HIGH Rhea] [log] Vex=8 [log] Rhea=15 [HIGH Rhea] [log] Vex=17 [HIGH Vex]`

**11.**

1. Zero lines of ScoreBoard change.

```cpp
board.Subscribe([reached = false](const string& who, int total) mutable {
    if (!reached && total >= 100) {
        reached = true;
        cout << "[100 CLUB] " << who << " ";
    }
});
```

2. A dangling reference: `high` is destroyed when the function returns, but the lambda still refers to it, so the next Record reads and writes dead memory (undefined behavior).
3. Observer.

**12.**

```cpp
string WarTable::Status() const {
    string status = "Ready to play";
    if (game_.isGameOver()) {
        status = "Game Over: " + game_.winnerName();
    } else if (last_.winner == 1) {
        status = game_.getPlayer1().getName() + " wins the round!";
    } else if (last_.winner == 2) {
        status = game_.getPlayer2().getName() + " wins the round!";
    }
    if (last_.wasWar) {
        status += " (WAR!)";
    }
    return status;
}
```

**13.**

```cpp
Element SeatBox(const SeatView& seat) {
    return vbox({
        text(seat.name) | bold | center,
        text("Cards: " + std::to_string(seat.cardsLeft)) | center,
        text(seat.lastCard) | center,
    }) | border;
}

auto renderer = Renderer(buttons, [&] {
    TableView view = table.View();
    return vbox({
        text("WAR") | bold | center,
        hbox({ SeatBox(view.left), text(" VS ") | center, SeatBox(view.right) }) | center,
        text(view.status) | center,
        buttons->Render() | center,
    }) | border;
});
```

**14.**\
Game-side types the view must know: Before: Game, Player, RoundResult, Card. After: only TableView and SeatView (plain data).\
Where the "who won" text is built: Before: in the renderer (the view). After: `WarTable::Status()` (the game side).\
Work to add a `--text` console view: Before: copy all the status logic and getter chains. After: just print the fields of `table.View()`.\
Can you test the status text without a screen? Before: No. After: Yes, check `table.View().status`.\
The complexity moved into WarTable, on the game side. That's better because it's in one place, next to the rules it depends on, shared by every view, and testable without a screen.

**15.**\
a. Strategy\
b. Factory\
c. Observer\
d. Facade\
e. Adapter\
f. RAII\
g. Strategy

**16.**

1. `public: string playerCards[12]; int playerCount; ...` (public data): breaks encapsulation
2. `Card* deck = new Card[52];` with `// no destructor` (leak, unsafe copies): breaks Rule of Three/Zero (use `vector<Card>` or a Deck member)
3. `string playerCards[12];` plus separate counts, cards stored as strings like "10H": should be composition with real types (a Hand with `vector<Card>`)
4. `cout << ...` / `cin >> choice;` inside `play()`, mixed with the game rules: breaks SRP (separate I/O from rules)
5. `if (dealerStyle == "cautious" ...) else if (... "normal" ...) else if (... "reckless" ...)`: breaks OCP (use Strategy)

**17.** (Sample design)\
Card: one card's rank and suit. Data: `int rank_; Suit suit_;`\
Deck: holds and shuffles cards, deals one. Data: `vector<Card> cards_;` (composition)\
Hand: a set of cards and its total (handles aces). Data: `vector<Card> cards_;` (composition)\
HitStrategy (abstract): decides hit or stand. Cautious, HouseRule, and Reckless inherit from it.\
Dealer: plays the dealer's hand. Data: `Hand hand_; unique_ptr<HitStrategy> strategy_;` (composition)\
BlackjackGame: rules only, no I/O. Data: `Deck deck_; Hand player_; Dealer dealer_;` (composition). Methods like `Hit()`, `Stand()`, `IsOver()`, `Result()`.\
GameView (abstract): shows the table and asks hit or stand. ConsoleView and TuiView inherit from it, and each holds `BlackjackGame& game_;` (association).\
main(): owns the BlackjackGame and a `unique_ptr<GameView>`.
