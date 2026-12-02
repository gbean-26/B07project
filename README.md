# B07project

A text-based chess game in C++.

- **Due Date 1:** Tuesday, November 17, 2026, 5:00 pm EST
- **Due Date 2:** Tuesday, December 2, 2026, 5:00 pm EST

## Building and Running

Compile in the project folder:

```bash
make
```

Run the game:

```bash
./chess
```

On a Mac, if it can't find headers like `<string>`, compile with this instead:

```bash
make CXX="xcrun clang++ -isystem /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1"
./chess
```

Type the commands below after starting `./chess`, one per line.

`make clean` removes the object files, dependency files and the executable.

## How to Use

### Starting a Game

Type `game <white-player> <black-player>`.

Each player can be `human` or `computer[1]` to `computer[4]` (`computer1` to `computer4` also work).

Examples:

- `game human human`: two humans
- `game human computer[1]`: human is White, level 1 computer is Black
- `game computer[1] computer[1]`: two computers

Computer levels:

- Level 1: random legal moves
- Level 2: prefers moves that capture or give check
- Level 3: looks 2 moves ahead and counts material
- Level 4: uses an opening book, then looks 4 moves ahead

White moves first in a normal game.

### Making Moves

| Command | Action |
| --- | --- |
| `move e2 e4` | Move the piece on e2 to e4 |
| `move e1 g1` | Castle kingside as White |
| `move e1 c1` | Castle queenside as White |
| `move e7 e8 Q` | Move a pawn to e8 and promote it to a queen |
| `move` | Let the computer make its move |
| `resign` | Give up (the other player wins) |

You can promote to `Q`, `R`, `B` or `N` (upper or lower case). The new piece is the same colour as the pawn.

Illegal moves are rejected. The board is printed after every move command.

Computers only move when you type `move`, even when two computers are playing.

### Move History

`history` prints the moves from the current game, for example:

```text
1. White: e2-e4
2. Black: e7-e5
3. White: g1-f3
```

- Human and computer moves are both saved. Illegal moves are not.
- Promotions show the new piece, like `a7-a8=Q`.
- The history stays after a game ends and is cleared when a new game starts.
- If there are no moves yet it prints `No moves recorded.`
- It takes no arguments and doesn't work in setup mode.

### Custom Board Setup

Type `setup` when no game is running. Setup starts with an empty board.

| Command | Action |
| --- | --- |
| `+ K e1` | Put a white king on e1 (replaces any piece there) |
| `+ k e8` | Put a black king on e8 |
| `- e1` | Remove the piece on e1 |
| `= white` | White moves first |
| `= black` | Black moves first |
| `done` | Leave setup if the board is valid |

Uppercase letters are white pieces and lowercase letters are black pieces: `K`, `Q`, `R`, `B`, `N` and `P`.

`done` only works if:

- each side has exactly one king
- neither king is in check
- there are no pawns on the first or last row

Then start a game as usual, for example:

```text
game human human
```

The custom board is only used for that game. The next game starts from the normal position unless you do setup again.

### Results and Scores

The game prints check, checkmate, stalemate and resignations.

- A win gives the winner 1 point.
- A draw gives each player 0.5 points.
- Scores add up over all the games in one run.

Press Ctrl+D on an empty line to quit. The final score is printed, for example:

```text
Final Score:
White: 1
Black: 1
```
