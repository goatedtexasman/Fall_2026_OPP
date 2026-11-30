# W07 Answer Key — Templates

**Kayden Conner**

**1.**\
a. parameter; argument\
b. deduction\
c. instantiation; compile\
d. typename

**2.**\
a. T = int; prints 7\
b. T = double; prints 2.5\
c. ERROR\
d. T = double; prints 9.2\
e. T = char; prints a ('a' = 97 > 'Z' = 90)\
f. T = string; prints apple ('a' > 'B' in ASCII)\
Why (c) fails: 4 makes T = int and 9.2 makes T = double. The two deductions conflict, and no conversions happen during deduction. Fix: `Larger(4.0, 9.2)` or `Larger(static_cast<double>(4), 9.2)`.

**3.** `T total{}` (default/value construct), `+=` (add-assign), copying/returning T by value (copy constructor), and `total / values.size()` (divide a T by a `size_t`).

**4.**\
a. 7.5\
b. 7 (integer division: 15 / 2)\
c. ERROR: string has no `/` operator\
The error points inside Average, at the line `return total / values.size();` (the compiler notes it was instantiated from main).

**5.**

```cpp
bool operator>(const Player& left, const Player& right) {
    return left.Score() > right.Score();
}
```

(winner is Malakai, 92)\
Meaning: the template defines an interface (its requirements). Any type that supplies those operations can use it, so the template stays general and works for every type that fits.

**6.**

```cpp
template <typename T>
Box<T>::Box(const T& value)
    : value_(value) {
}

template <typename T>
const T& Box<T>::Get() const {
    return value_;
}

template <typename T>
T Box<T>::Replace(const T& new_value) {
    T old = value_;
    value_ = new_value;
    return old;
}
```

(The two things: the `template <typename T>` line, and `Box<T>::` before each name.)

**7.**\
a. F\
b. F (the constructor is explicit)\
c. T\
d. T\
e. F (they go in the header)\
f. T

**8.**

1. Y
2. N: `Inventory<int, 4>` and `Inventory<int, 8>` are different types
3. N: `n` is not a compile-time constant
4. Y
5. Y
6. Y
7. N: string has no `++`

Lines 6 and 7 show that member functions of a class template are only generated when they're called, so `Counter<string>` is fine until `Increment()` is used.

**9.**\
Template argument: the size is fixed at compile time, so it can use a `std::array` (no heap) and mistakes are caught early.\
Constructor argument: the size can be chosen at run time (user input, a file), and all inventories are the same type, so they can be stored or passed together.

**10.**\
a. blue\
b. gold\
c. 3\
d. gold\
e. green\
f. The first `s.Pop()` removes red; the second throws `underflow_error("Stack::Pop on empty stack")` (uncaught, so the program terminates).

**11.**

```cpp
bool Contains(const T& item) const {
    for (const T& element : items_) {
        if (element == item) {
            return true;
        }
    }
    return false;
}
```

New requirement: T must support `==`.\
Yes. `Stack<Card>` still works as long as you never call Contains.

**12.** Any two: read or change any element by index (`s[0] = ...`), insert or erase in the middle (`s.insert(s.begin(), x)`), sort it, or iterate and modify from the bottom.

**13.**\
a. Thorin 85\
b. Malakai 92, Thorin 85\
c. Malakai 92, Thorin 85, Jordan 77\
d. Rhea 99, Malakai 92, Thorin 85\
e. Rhea 99, Malakai 92, Thorin 85 (Vex 80 is added, then dropped)

**14.** Only line (3) fails (Monster has no `Score()`). Line (2) is fine because only the constructor is generated; `Submit` (which calls `Score()`) isn't generated until it's called. Line (1) is fine because the lambda only needs `Score()` results that support `>`, and double does.

**15.**

```cpp
class RankedMonster {
public:
    explicit RankedMonster(const Monster& monster)
        : monster_(monster) {
    }
    string Name() const {
        return monster_.Species();
    }
    int Score() const {
        return monster_.HitPoints();
    }
private:
    Monster monster_;
};
```

**16.**

1. Each must publicly inherit from Rankable and override `Name()` and `Score()` (Monster can't, since it's a library class).
2. One shared type, e.g. double. `Player::Score()` must change to return double to match.
3. Mix different types (Players and Teams) on one board, chosen at run time.

**17.**\
Where the interface is written down: Template: only implicitly, in the template's code. Abstract base: the pure virtual functions in Rankable.\
When a missing method is caught: Template: at compile time, when the member that uses it is instantiated (error inside the template). Abstract base: at compile time, when you try to create the derived object (it's still abstract).\
Can one board mix Players and Teams? Template: No. Abstract base: Yes.

**18.**\
a. {72, 88, 100}\
b. {95, 88, 100}\
c. {41, 63}

**19.**

```cpp
class Between {
public:
    Between(int low, int high)
        : low_(low), high_(high) {
    }
    bool operator()(int value) const {
        return value >= low_ && value <= high_;
    }
private:
    int low_;
    int high_;
};
```

(Result: {72, 88, 63})\
A plain function is called with one argument only, so it can't remember 60 and 90 without hard-coding them or using globals. The class has state: data members that store the bounds.

**20.**\
a. 5, 4, 1, 1\
b. "orc", "elf", "wizard", "dragon"

**21.**

1. No. Different template arguments make different types (Compare is part of the type).
2. `less<int>` (the default), which uses `<`, so it sorts ascending.
3. When the ordering must be chosen or changed at run time (e.g., the user picks the sort order), or when lists with different orderings need to be the same type.

**22.**\
a. `level = 7`\
b. `alive = yes`\
c. `name = "Thorin"`\
d. `flags = [yes, no]`\
e. `party = ["Thorin", "Rhea"]`\
f. `grid = [[1, 2], [3]]`\
g. `name = Thorin` (no quotes)

**23.**

1. T is `char[7]` (a character array, not a string), so the primary Formatter runs and uses `<<`, which prints Thorin with no quotes.
2. `Formatter<vector<T>>` matches with T = `vector<int>`. For each element it calls `Formatter<vector<int>>` (the same partial specialization), which calls the primary `Formatter<int>`.
3. `alive = 1`. The primary template handles it, and `<<` prints a bool as 1.

**24.**\
a. (1); 30\
b. (1); 3.75\
c. (2); 3\
d. (1); "abcd"\
Without (2): T = bool, so sum is a bool and it returns true. That only tells you whether any value is true, not how many.

**25.**\
a. Template\
b. Virtual\
c. Template\
d. Virtual\
e. Both

**26.**\
a. 1\
b. 0\
c. 0\
d. 4\
e. 2\
f. 1

**27.**

1. `Counted<Coin>` and `Counted<Gem>` are two different classes, so each has its own static `alive_`.
2. No. `operator<` takes two of the same Derived type (Coin, Coin) or (Gem, Gem); there is no `operator<` for a Coin and a Gem.
3. You'd write `const Comparable& other`. Then Coin's LessThan would accept any Comparable, even a Gem, so it would need a downcast (`dynamic_cast`) to read `cents_`. That loses type safety and adds a virtual call.

**28.**\
a. Y\
b. N: no `Name()` or `Score()`\
c. N: int has no member functions\
d. Y\
e. N: `Name()` returns int, which isn't convertible to string\
f. N: `Score()` isn't const, so it can't be called on a `const T&`\
Ghost: a concept only checks syntax (the operations exist and compile), not meaning. It can't check that a score is really a number.

**29.**

```cpp
template <typename T>
concept Printable = requires(const T& item) {
    cout << item;
};

template <Printable T>
void PrintAll(const vector<T>& items)
```

**Case A:** Link error: undefined reference to `Box<int>::Get()`. Box.cpp never sees `Box<int>` used, so it never generates that version, and main.cpp only sees the declaration. Fix: put the definitions in Box.h.

**Case B:** N

1. Missing `template <typename T>` before the definition.
2. `Box::` should be `Box<T>::`

```cpp
template <typename T>
const T& Box<T>::Get() const {
    return value_;
}
```

**Case C:** N. `slots` is a run-time value, and template arguments must be known at compile time. Redesign: take the capacity as a constructor argument and store items in a `vector<T>` (check the limit in Add).

**Case D:** N. Stack has no constructor that takes a T, so CTAD has nothing to deduce from (later Push calls don't count). `Box b{2.5}` worked because its constructor takes a T. Fix: `Stack<int> s;`

**30.** (Sample; your answer may differ.) Template: a `Pile<T>` / `Stack<T>` with T = Card, used for the deck, discard pile, and hand, since the same code works for any item type. Virtual hierarchy: GameView (ConsoleView vs. TuiView), because which view is used is chosen at run time and each behaves differently.
