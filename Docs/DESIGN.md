# Introduction

# Overview

# Design
### UML
```mermaid
classDiagram
    direction LR

    class Position {
        +int row
        +int col
        +operator==(other: Position) bool
        +operator+(other: Position) Position
        +operator+=(other: Position) Position&
    }

    class Move {
        +Position from
        +Position to
        +string promotionChoice
    }

    class BoardSetup {
        +string[8][8] layout
        +string startingColour
    }

    class Pieces["Pieces (abstract)"] {
        -bool moved
        +possibleMoves(board: Board, from: Position) vector~Position~*
        +captureMoves(board: Board, from: Position) vector~Position~*
    }

    class Pawn {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }
    class Knight {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }
    class Bishop {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }
    class Rook {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }
    class Queen {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }
    class King {
        +possibleMoves(board: Board, from: Position) vector~Position~
        +captureMoves(board: Board, from: Position) vector~Position~
    }

    Pieces <|-- Pawn
    Pieces <|-- Knight
    Pieces <|-- Bishop
    Pieces <|-- Rook
    Pieces <|-- Queen
    Pieces <|-- King

    class Board {
        -unique_ptr~Pieces~[8][8] grid
        -string currentTurn
        -Position enPassant
        +initialize(setup: BoardSetup) void
        +isLegal(move: Move) bool
        +updateBoard(move: Move) bool
        +isAttacked(square: Position, byColour: string) bool
        +isInCheck(colour: string) bool
        +isCheckmate(colour: string) bool
        +isStalemate(colour: string) bool
        +legalMoves(colour: string) vector~Move~
        +print() void
    }

    class Player["Player (abstract)"] {
        +chooseMove(board: Board) Move*
    }
    class Human {
        -Move pendingMove
        +chooseMove(board: Board) Move
    }
    class Computer {
        -mt19937 rng
        -levelOneMove(board: Board) Move
        +chooseMove(board: Board) Move
    }

    class Stage1["stage1.h / stage1.cc"] {
        <<module>>
        +legalMovesFrom(board: Board, from: Position) vector~Move~
        +stageOneMove(board: Board, colour: string, rng: mt19937) Move
    }

    Player <|-- Human
    Player <|-- Computer

    class GameManagement {
        -handleSetup(command: string) void
        -startGame(whiteLevel: int, blackLevel: int) void
        -readsCommand() string
        -handleMoves(move: Move) bool
        -endGame() void
        -resign() void
        -updateScore(result: string) void
        -printScore() void
        +run() void
    }

    Board "1" *-- "0..64" Pieces : owns
    GameManagement "1" *-- "1" Board : owns
    GameManagement "1" *-- "0..2" Player : owns
    GameManagement "1" *-- "1" BoardSetup : customSetup

    Human "1" *-- "1" Move : pendingMove
    Move "1" *-- "2" Position : from and to

    Board ..> BoardSetup : initializes from
    Board ..> Move : validates and applies
    Pieces ..> Board : reads squares
    Pieces ..> Position : movement coordinates

    Player ..> Board : chooses using board
    Player ..> Move : returns
    GameManagement ..> Move : parses commands

    Computer ..> Stage1 : calls stageOneMove
    Stage1 ..> Board : requests legalMoves
    Stage1 ..> Move : returns

```

# Design

# Resillience to Change

# Answers to Questions
Q1: Chess programs usually come with a book of standard opening move sequences, which list
accepted opening moves and responses to opponents’ moves, for the first dozen or so moves of the game.
Although you are not required to support this, discuss how you would implement a book of standard openings
if required.

To allow the computer to play standard openings, we would create an Opening class that reads opening move sequences from a file.
We would also need to add a move history tracker by storing a linked list of move records in GameManagement. Each node would contain the player’s colour, 
piece type, starting position, destination position, and promotion choice if applicable. After each successful move, we would append a node to the end of list. 

The Opening class would read this list in order to compare it with stored opening sequences. The history would reset when a new game starts.
By comparing the current game’s move history with the stored sequences. If the history matches the beginning of an opening, this Class will return the next possible move. 
Computer would receive a suggested move from the Opening class and call Board’s isLegal() function to confirm that it follows the rules and does not leave its own king in check before sending to Board.
If the opponent deviates from the stored sequences, the sequence ends, or no suggested move is legal, Computer would fall back to its set difficulty based move selection.
Keeping opening sequences in a separate file would allow us to add openings without changing the move-selection code. We would also be able to use this class for higher difficulty levels, 
while levels 1 and 2 would continue using their existing move-selection strategies.
Note, this will only work during default position and not if user used a custom setup. Custom setup will defualt to set difficulty move selection. 

Q2: How would you implement a feature that would allow a player to undo his/her last move? What
about an unlimited number of undos?

We would implement undo using a linked list of move records stored in GameManagement as described from the question above. 
We would add an undoMove() function to GameManagement. It would remove the last node from the list, reset Board to the saved initial configuration, and replay the remaining moves in order. 
Replaying would reconstruct the position, including captured pieces, promotions, castling, en passant, and whose turn it is, without adding duplicate history records or updating scores.

To support one undo, we will only allow this operation after a new played move. To support unlimited undos, we would allow repeated calls until the list is empty.
If the linked list is empty, the function would leave the board unchanged and report an error that there are no moves to undo.

Q3: Variations on chess abound. For example, four-handed chess is a variant that is played by
four players (search for it!). Outline the changes that would be necessary to make your program into a
four-handed chess game.

To support four-handed chess, the Board class would need a larger grid and a way to identify squares outside the playable area as grid is not a square. 
initialize() would place four sets of pieces, and print() would display the larger board and distinguish all four players.
Pieces and Players would support four player colours instead of only white and black. Most pieces could retain their existing movement patterns, but their movement functions would be fitted to new board.

GameManagement will need to be able to store four players, and cycle through turns. This includes resignation, elimination, scoring, and ending the game. 
Additionally, move valdations and checks will now need to check attacks from all players. Checkmates and stalmates will only eliminate one player and not instantly end the game. 
Lastly, setup commands and validation would also be extended to handle four colours, four kings, and the new starting positions.

# Reflection 
1. What lessons did this project teach you about developing software in teams?

2. What would you have done differently if you had the chance to start over?

# Extra Credit Features

# Final Questions

# Conclusion
