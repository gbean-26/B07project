# Chess Project Demo

## Introduction

Our project is a terminal-based chess game. It supports human and computer players, four computer difficulty
levels, custom board setups, scoring, and move history.
We will demonstrate the required chess rules, explain the main design decisions, and show our extra features.

## Presentation Responsibilities

- Jayden: commands, game management, setup, scoring and move history.
- Gyungbin: piece movement, Board validation and special moves.
- Isaac: computer players, difficulty levels and the opening book.

## 1. Build and Start the Program

Build and launch the game:
    make
    ./chess
Explain that main.cc creates GameManagement and calls run().

## 2. Basic Gameplay and Invalid Moves

Start a human-versus-human game:

    game human human
    move e2 e4
    move e7 e5
    move g1 f3

Show that the board updates and turns alternate after successful moves.

Try an illegal move and a malformed command:

    move a7 a4
    move z9 a4

Explain that rejected moves leave the board and current turn unchanged.
GameManagement checks command syntax, while Board checks chess legality.

## 3. Resignation and Scoring

Enter:

    resign

Explain that the current player resigns and the opponent receives one point.

Start another game to show that a session can contain multiple games.
Scores carry over between games.

## 4. Custom Setup

Enter setup mode while no game is running:

    setup

Demonstrate the setup commands:

    + K e1
    + k e8
    + R a1
    - a1
    = black
    done

Start the custom game:

    game human human

Show that Black moves first because of the setup command.

Also demonstrate that setup cannot finish when:
- A king is missing or there is more than one king of a colour.
- A pawn is on the first or last rank.
- Either king is in check.

Use a prepared input file for the invalid setup examples.

## 5. Check, Checkmate and Stalemate

Use prepared input files to demonstrate:

- Check: the game reports check and allows a legal response.
- King safety: a move that leaves the player's king in check is rejected.
- Checkmate: the king is in check and the player has no legal moves.
- Stalemate: the player has no legal moves but is not in check.

Explain that checkmate awards one point to the winner.
Stalemate awards half a point to each player.

## 6. Special Moves

Use short, prepared positions and command sequences.

### Castling

Show legal castling and explain that Board moves both the king and rook.

Show a rejected castle, such as castling through an attacked square.

### En Passant

Show a pawn moving two squares, followed immediately by an en passant
capture. Point out that the captured pawn is removed from a different
square than the capturing pawn's destination.

Show that en passant is unavailable after an intervening move.

### Promotion

Move a pawn to the last rank and specify a promotion choice:

    move e7 e8 Q

Use a prepared position where this move is legal.
Show that the pawn is replaced by the selected piece.

## 7. Computer Players

Start a human-versus-computer game:

    game human computer1
    move e2 e4
    move

Explain that 'move' command asks the computer player to choose and play a move.

Demonstrate each difficulty using prepared positions:

- Level 1: selects a random movable piece and a random legal move.
- Level 2: prefers captures and moves that give check.
- Level 3: searches its move and the opponent's replies using minimax.
- Level 4: uses an opening book, deeper search, alpha-beta pruning
  and an endgame evaluation.

Explain that random choices can produce different demonstrations.
Use positions that clearly show each level's priorities rather than
depending on one particular random move.

## 8. Extra Feature: Move History

During a game, enter:

    history

Show that history:
- Records successful human and computer moves.
- Does not record rejected moves.
- Preserves the order of moves.
- Records promotion choices.
- Clears when a new game starts.

Explain that the output uses coordinate notation, such as
"White: e2-e4", rather than standard algebraic notation.

MoveHistory uses a singly linked list with unique_ptr ownership
and a non-owning tail pointer for efficient appending.

## 9. Extra Feature: Opening Book

Start a standard game with a level 4 computer.

Explain that level 4 looks up the current position in its opening book.
When legal book moves are available, it selects one.
Otherwise, it uses its normal search.

Point out the relevant implementation in stage4.cc so the opening-book
behaviour is supported by the code, rather than inferred from a move alone.

## 10. Design Walkthrough

Briefly show the UML and explain the main responsibilities:

- Pieces generates movement candidates for each piece type.
- Board owns the pieces, validates moves and updates the position.
- Player subclasses provide human or computer moves.
- GameManagement interprets commands and controls the game session.
- MoveHistory stores the moves for display.

Explain how smart pointers manage ownership, and how Board's deep copy
constructor lets computer players explore positions without changing
the live game.

## 11. Testing and Limitations

Show the existing test suite and explain which rules it covers.
Run the suite using the project's test instructions.

Distinguish automated checks from manual demonstrations.
Discuss the computer's fixed search depth and the limitations this creates.