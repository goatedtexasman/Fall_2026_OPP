# W08 Answer Key — Object Lifetime & Ownership

**Kayden Conner**

**1.** `+A +B +C copy:B' visit -B' -B +D end -D -A`

**2.**

1. C. It was made with `new` and never deleted (a leak).
2. `c` is only a raw pointer. Destroying a pointer doesn't delete what it points to; a raw pointer doesn't own anything.

**3.**\
`IntStack a(10);` — ctor\
`IntStack b = a;` — copy ctor\
`IntStack c(a);` — copy ctor\
`c = b;` — copy assign\
`Show(a);` — copy ctor\
`Peek(a);` — none\
`IntStack* p = &a;` — none\
`a = a;` — copy assign\
`IntStack b = a;` isn't an assignment because b is being created on that line. It's initialization of a new object, so the copy constructor runs; assignment only happens to an object that already exists.

**4.**\
`IntStack b = a;` — shallow copy: a and b point to the same array. At the end of main both destructors `delete[]` it, a double delete (crash / undefined behavior).\
`c = b;` — c's own array is leaked (its pointer is overwritten), and c now shares b's array, so it gets deleted twice at the end.\
Rule of Three: destructor, copy constructor, copy assignment operator.

**5.**\
Version 1: Shallow copy. It copies the pointer, so the old array leaks and both objects share one array (double delete later).\
Version 2: No self-assignment check. With `a = a` it deletes its own array first, then copies from the freshly allocated (garbage) array, so the data is lost.\
Version 3: `a = b = c;` no longer compiles. `operator=` returns void, so `b = c` gives nothing to assign to a. It must return `IntStack&` (`*this`).

**6.**

```cpp
IntStack& operator=(const IntStack& other) {
    if (this == &other) {
        return *this;
    }
    int* new_data = new int[other.capacity_];
    for (int i = 0; i < other.size_; ++i) {
        new_data[i] = other.data_[i];
    }
    delete[] data_;
    data_ = new_data;
    size_ = other.size_;
    capacity_ = other.capacity_;
    return *this;
}
```

**7.**

```cpp
other.data_ = nullptr;
other.size_ = 0;
other.capacity_ = 0;
```

1. other's destructor deletes the array the new object now owns, leaving a dangling pointer (and a double delete later).
2. O(n): allocate a new array and copy all n items.
3. Copying pointers and ints can never fail. `new` can throw (`bad_alloc`) when memory runs out.

**8.**\
a. F\
b. T\
c. F\
d. F\
e. T

**9.**\
`Tracer a("A");` — `+A`\
`Tracer b = a;` — `copy:A'`\
`Tracer c = std::move(a);` — `move:A*`\
`Tracer d = MakeTracer();` — `+T`\
`v.push_back(b);` — `copy:A''`\
`v.push_back(std::move(b));` — `move:A'*`\
`v.push_back(Tracer("X"));` — `+X move:X* -~`\
`v.emplace_back("Y");` — `+Y`

**10.**

1. Copy elision (guaranteed in C++17): it built the Tracer directly in d.
2. `push_back(Tracer("X"))` makes a temporary, moves it into the vector, then destroys the temporary. `emplace_back("Y")` builds the object right inside the vector: no temporary, no move.
3. `~`; Yes, it's still valid (it can be destroyed or assigned a new value).

**11.**\
Plain: move\
WithDtor: copy\
WithCopy: copy\
Cost: declaring the destructor stops the compiler from generating the move operations, so every "move" silently becomes a (slower) copy.

**12.**

```cpp
class IntStack {
public:
    explicit IntStack(int capacity)
        : capacity_(capacity) {
        data_.reserve(capacity);
    }
    void Push(int value) {
        if (Size() >= capacity_) {
            throw overflow_error("IntStack::Push on full stack");
        }
        data_.push_back(value);
    }
    int Pop() {
        if (data_.empty()) {
            throw underflow_error("IntStack::Pop on empty stack");
        }
        int top = data_.back();
        data_.pop_back();
        return top;
    }
    int Top() const {
        if (data_.empty()) {
            throw underflow_error("IntStack::Top on empty stack");
        }
        return data_.back();
    }
    int Size() const {
        return static_cast<int>(data_.size());
    }
private:
    vector<int> data_;
    int capacity_;
};
```

The `vector<int>` member does: its own destructor, copy, and move run automatically through the compiler-generated special members.

**13.**\
`FileHandle log("game.log");` — Y\
`FileHandle copy = log;` — N: copy constructor is deleted\
`Save(FileHandle f);` then `Save(log);` — N: pass by value needs a copy\
`Save(FileHandle& f);` then `Save(log);` — Y: borrows by reference, no copy\
`logs.push_back(log);` — N: push_back copies into the vector

**14.**\
Card: Zero\
Hand: Zero\
Party: copying deleted\
Matrix: Three/Five\
Player: Zero

**15.**

1. `+guard done -guard +guard -guard caught:boom`
2. Yes; the scores array (100 ints) leaked.
3. `vector<int> scores(100);` (or `auto scores = make_unique<int[]>(100);`), and remove the `delete[]` line.

**16.**

```cpp
class LogScope {
public:
    explicit LogScope(const string& name)
        : name_(name) {
        cout << "enter " << name_ << " ";
    }
    ~LogScope() {
        cout << "exit " << name_ << " ";
    }
    LogScope(const LogScope&) = delete;
    LogScope& operator=(const LogScope&) = delete;
private:
    string name_;
};
```

Output: `enter outer enter inner exit inner exit outer caught`

**17.**\
a. 1\
b. No, `unique_ptr` can't be copied (move only)\
c. 1\
d. 2\
e. 1\
f. 1\
g. 0\
h. `-S` (the count hits 0, so the Tracer is destroyed)\
i. 1\
The "U" Tracer is destroyed when b goes out of scope (end of the enclosing block).

**18.**

1. `mustangs.use_count()` = 2, `rhea.use_count()` = 2
2. Only "end". Neither ~Team nor ~Player runs, because each holds a `shared_ptr` to the other, so both counts drop to 1, never 0 (a reference cycle / leak).
3. Player's `team_` becomes `weak_ptr<Team>`.

**19.**\
Inspect: B\
Discard: A\
Track: D\
MaybeShow: E\
Draw: C\
TopCard: F

**20.**\
Hand holds its cards: value\
main() holds the GameView: unique_ptr\
ConsoleView needs the game: reference\
Sprites share a texture: shared_ptr\
Player remembers its Team: weak_ptr\
Party holds Warriors and Wizards: unique_ptr

**21.** Card is a simple, non-polymorphic value type, so storing it by value is simpler and safe (no heap, copies work, Rule of Zero). Character is a polymorphic base class: storing Warriors in a `vector<Character>` would slice off the derived part and lose virtual behavior, so it needs pointers, and `unique_ptr` because the Party owns its members.

**Case A:** It returns a reference to a local string that's destroyed when the function returns (dangling reference, undefined behavior). Fix: return `string` by value.

**Case B:** `push_back` can make the vector grow and move its strings to a new block of memory, freeing the old one, so `first` now refers to freed memory. (Fix: use an index, reserve first, or take the reference after the pushes.)

**Case C:** Both `unique_ptr`s own the same pointer, so both delete it at the end of the scope (double delete, crash). Habit: use `make_unique` and never hand the same raw pointer to two owners.

**Case D:** Usually prints "Welcome, " with an empty name. Not guaranteed: a moved-from string is valid but in an unspecified state.
