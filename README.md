# GridMind

GridMind is a clean, console-based, object-oriented Tic-Tac-Toe (X-O) game written in C++17. It supports Player vs. Player and Player vs. Computer play, three AI difficulty levels, persistent score tracking across rounds, and full input validation.

## Features

- **Two game modes:** Player vs. Player and Player vs. Computer.
- **Symbol selection:** choose to play as `X` or `O`.
- **First-move selection:** choose which symbol moves first.
- **Input validation:** rejects invalid types, out-of-range coordinates, and occupied cells.
- **Round flow:** play the next round, reset the scoreboard, start a new game, or exit.
- **Unbeatable mode:** the `Hard` difficulty uses full Minimax search and cannot be beaten.

## Object-Oriented Design

GridMind is built around four OOP principles:

### Encapsulation
- `Board` privately owns the 3x3 grid (`std::array<char, 9>`). It exposes only controlled operations: `place`, `undo`, `isWin`, `isFull`, `isDraw`, `availableMoves`, `at`, and `display`. Internal state can never be corrupted from outside.
- `Game` privately owns score counters (`X` wins, `O` wins, draws), the starting player, and the two player references. It exposes `playRound`, `resetScores`, and manages turn/round flow internally.

### Abstraction
- `Player` is an abstract base class declaring the pure virtual `chooseMove(const Board&)`.
- `Strategy` is an abstract base class declaring the pure virtual `chooseMove(const Board&, char, char)`.

Both define *what* must be done while hiding *how* it is done.

### Inheritance
- `HumanPlayer` and `ComputerPlayer` derive from `Player`.
- `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` derive from `Strategy`.

### Polymorphism & Strategy Pattern
`Game` operates purely on `Player*` pointers, calling `chooseMove` without caring whether the player is human or computer. `ComputerPlayer` holds a swappable `Strategy*` (via `setStrategy`), so its behaviour can be changed at runtime. This is the Strategy design pattern: the algorithm is selected independently of the player that uses it.

## AI Strategies

- **Easy (`RandomStrategy`):** picks a uniformly random cell from the available moves.
- **Medium (`MediumStrategy`):** plays in this priority order: (1) win immediately if possible, (2) block the opponent's immediate win, (3) take the center `(2, 2)` if free, (4) otherwise pick a random cell.
- **Hard (`MinimaxStrategy`):** recursively searches the full game tree with the Minimax algorithm, alternating between maximizing and minimizing players. Because it explores every possible continuation, it is unbeatable; the best a human can do is draw.

## Build and Run

A C++17 compiler is required. From inside the `GridMind` directory:

```sh
g++ -std=c++17 GridMind.cpp -o GridMind
```

Then run it:

```sh
./GridMind
```

On Windows, the commands are:

```sh
g++ -std=c++17 GridMind.cpp -o GridMind.exe
GridMind.exe
```

To build with all common warnings enabled:

```sh
g++ -std=c++17 -Wall -Wextra GridMind.cpp -o GridMind
```

## Project Structure

```text
GridMind/
├── GridMind.cpp   Full source: Board, Game, Player/Strategy hierarchies, AI, main
├── README.md      This documentation
└── .gitignore     Ignores compiled binaries and object files
```
