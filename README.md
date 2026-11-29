# B07project

A text-based chess game written in C++.

- **Due Date 1:** Tuesday, November 17, 2026, 5:00 pm EST
- **Due Date 2:** Tuesday, December 1, 2026, 5:00 pm EST

## Building and Running

Open a terminal in the project folder and compile:

```bash
make
```

Then start the game:

```bash
./chess
```

If your Mac reports that standard headers such as `<string>` cannot be found, use this workaround:

```bash
make CXX="xcrun clang++ -isystem /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1"
./chess
```

Enter the commands below after starting `./chess`. Press Enter after each command.

To remove generated object files, dependency files, and the executable:

```bash
make clean
```

## How to Use

### Starting a Game

Enter `game <white-player> <black-player>`.

Each player can be `human` or `computer[1]` through `computer[4]`.
The forms `computer1` through `computer4` are also accepted.

Examples:

- `game human human` — two human players
- `game human computer[1]` — human as White, level 1 computer as Black
- `game computer[1] computer[1]` — two computer players

Level 1 selects random legal moves. Levels 2–4 are still under development.

White moves first in a standard game.

### Making Moves

| Command | Action |
| --- | --- |
| `move e2 e4` | Move a piece from e2 to e4 |
| `move e1 g1` | Castle kingside as White, if legal |
| `move e1 c1` | Castle queenside as White, if legal |
| `move e7 e8 Q` | Move a pawn to e8 and promote it to a queen |
| `move` | Ask the current computer player to make a move |
| `resign` | Concede the game to the opponent |

Promotion choices are queen (`Q`), rook (`R`), bishop (`B`), or knight (`N`).
Promotion letters may be uppercase or lowercase; the promoted piece keeps the pawn’s colour.

Illegal moves are rejected. The board is displayed after every move command.

Computer players move only when you enter `move`, including in computer-versus-computer games.

### Move History

Enter `history` to display the successful moves from the current game.

Example output:

```text
1. White: e2-e4
2. Black: e7-e5
3. White: g1-f3
```

- Records both human and computer moves.
- Rejected moves are not recorded.
- Uses starting and ending coordinates; promotions include the chosen piece, such as `a7-a8=Q`.
- History remains available after a game ends and resets when a new game starts.
- Prints `No moves recorded.` when the history is empty.
- Available outside setup mode. The command takes no arguments.

### Custom Board Setup

Enter `setup` when no game is running. Setup begins with an empty board.

| Command | Action |
| --- | --- |
| `+ K e1` | Place a white king on e1, replacing any existing piece |
| `+ k e8` | Place a black king on e8 |
| `- e1` | Remove the piece on e1 |
| `= white` | Set White to move next |
| `= black` | Set Black to move next |
| `done` | Finish setup if the position is valid |

Uppercase letters represent white pieces; lowercase letters represent black pieces.
Piece symbols are `K`, `Q`, `R`, `B`, `N`, and `P`.

To finish setup:

- There must be exactly one king of each colour.
- Neither king may be in check.
- No pawns may be on the first or last rank.

After leaving setup, select the players to start the game, for example:

```text
game human human
```

The custom setup is used for that game. A later game uses the standard starting position unless another custom setup is supplied.

### Results and Scores

The game reports check, checkmate, stalemate, and resignation.

- A win awards 1 point to the winner.
- A draw awards 0.5 points to each player.
- Scores carry over between games in the same session.

Press **Ctrl+D** on an empty input line to end the program and display the final scores.

Example:

```text
Final Score:
White: 1
Black: 1
```
