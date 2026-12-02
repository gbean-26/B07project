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
        -string colour
        -char symbol
        -bool moved
        #Pieces(colour: string, symbol: char)
        #slide(board: Board, from: Position, directions: vector~Position~, captures: bool) vector~Position~
        +getColour() string
        +getSymbol() char
        +getType() char
        +hasMoved() bool
        +setMoved() void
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
        -createPiece(symbol: string) unique_ptr~Pieces~$
        -findKing(colour: string) Position
        -leavesKingSafe(move: Move, kingPos: Position) bool
        -castlingAllowed(move: Move) bool
        +Board()
        +Board(other: Board)
        +initialize(setup: BoardSetup) void
        +getPieceAt(square: Position) Pieces
        +whoseTurn() string
        +isLegal(move: Move) bool
        +updateBoard(move: Move) bool
        +isAttacked(square: Position, byColour: string) bool
        +isInCheck(colour: string) bool
        +isCheckmate(colour: string) bool
        +isStalemate(colour: string) bool
        +legalMoves(colour: string) vector~Move~
        +enPassantTarget() Position
        +print() void
    }

    class Player["Player (abstract)"] {
        #string colour
        +Player(colour: string)
        +chooseMove(board: Board) Move*
        +isHuman() bool*
        +getColour() string
    }
    class Human {
        -Move pendingMove
        +Human(colour: string)
        +setMove(move: Move) void
        +chooseMove(board: Board) Move
        +isHuman() bool
    }
    class Computer {
        -int level
        -mt19937 rng
        -levelOneMove(board: Board) Move
        -levelTwoMove(board: Board) Move
        -levelThreeMove(board: Board) Move
        -levelFourMove(board: Board) Move
        +Computer(colour: string, level: int)
        +chooseMove(board: Board) Move
        +isHuman() bool
        +getLevel() int
    }

    Player <|-- Human
    Player <|-- Computer

    class MoveHistory {
        -unique_ptr~Node~ head
        -Node* tail
        +append(text: string) void
        +print() void
        +clear() void
    }

    class GameManagement {
        -Board board
        -MoveHistory moveHistory
        -double whiteScore
        -double blackScore
        -bool gameRunning
        -bool setupMode
        -unique_ptr~Player~ whitePlayer
        -unique_ptr~Player~ blackPlayer
        -BoardSetup customSetup
        -bool hasCustomSetup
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
    GameManagement "1" *-- "1" MoveHistory : moveHistory

    Human "1" *-- "1" Move : pendingMove
    Move "1" *-- "2" Position : from and to

    Board ..> BoardSetup : initializes from
    Board ..> Move : validates and applies
    Pieces ..> Board : reads squares
    Pieces ..> Position : movement coordinates

    Player ..> Board : chooses using board
    Player ..> Move : returns
    GameManagement ..> Move : parses commands
    GameManagement ..> Human : creates, calls setMove
    GameManagement ..> Computer : creates with level

```

# Design

### Computer levels
Each computer level has its own file (stage1.cc to stage4.cc) and Computer::chooseMove() calls the function for its level. Later levels reuse functions from earlier ones, like isCapture() from stage 2 and pieceValue() from stage 3.

Level 1 picks a random piece that can move, then a random legal move for that piece.

Level 2 picks a random move out of the moves that capture or give check. If there are none, it plays like level 1.

Level 3 uses a DFS (depth-first search) that goes 2 moves deep. For each of its moves, it tries every reply the opponent has and assumes the opponent plays their best one (minimax). Positions are scored by material: pawn = 1, knight and bishop = 3, rook = 5, queen = 9. Checkmate is worth more than any material and stalemate is 0. This is enough for it to take free pieces and stop leaving its own pieces hanging. If moves are tied, it prefers checks, otherwise it picks randomly.

Level 4 first checks the opening book (see Q1). If the position isn't in the book, it uses the same DFS as level 3 but goes 4 moves deep, with alpha-beta pruning added. Alpha-beta gives the same answer as the normal DFS, but it stops searching a move once it knows that move is worse than one it already found, so it's fast enough to go deeper. We sort captures to the front so it can skip more moves early. A move takes about 0.2 seconds on average.

Level 4's score is also material, but counted in 1/20 of a pawn so we could add an endgame bonus. When one side is up by about a rook or more and the other side has little left, the winning side gets points for pushing the other king to the edge or corner and for bringing its own king closer. Without this, level 4 couldn't finish easy endgames like king and queen against king, because every quiet move scored the same. The bonus is always less than a pawn, so it never gives up material for it. With 3 pieces or fewer on the board, it searches 6 moves deep instead of 4, since the last part of these mates needs a quiet move that depth 4 can't see. We tried allowing 4 pieces too, but some moves took several seconds.

In our testing, level 4 beat level 3 in 47 of 48 games and checkmated in all 100 endgame positions we tried. It still only looks at material, so it doesn't understand things like piece placement or pawn structure, and since it stops at a fixed depth it can miss a capture that happens right after the end of the search.

# Resillience to Change

# Answers to Questions
Q1: Chess programs usually come with a book of standard opening move sequences, which list
accepted opening moves and responses to opponents' moves, for the first dozen or so moves of the game.
Although you are not required to support this, discuss how you would implement a book of standard openings
if required.

We implemented an opening book for level 4 in stage4.cc. It has 24 common openings like the Italian Game, Ruy Lopez, Sicilian, French, Caro-Kann, Queen's Gambit and King's Indian. Each opening is stored as a string of moves in UCI notation (e.g. "e2e4 e7e5 g1f3 ..."), around 5 to 8 moves per side.

The first time level 4 needs a move, it builds the book by playing each opening on a board from the starting position and saving the move played at each position. A position is saved as a string of the 64 squares plus whose turn it is. If a move in an opening is illegal (like a typo), the rest of that opening is skipped.

On each turn, level 4 looks up the current position in the book. If there's a match, it picks one of the saved moves randomly. Moves like 1.e4 show up in many openings, so they get picked more often. We still check each move with Board::isLegal(), because the saved position doesn't include castling or en passant rights. If the position isn't in the book (the opponent played something else, the opening ran out, or the game came from setup mode), level 4 just searches like normal.

Originally we planned to compare the game's move history with the openings. We switched to looking up the position because Computer only gets the Board, so we didn't have to change the Player interface. It also works when the same position is reached with the moves played in a different order.

The openings are kept in a list in stage4.cc, so adding a new one is just adding a line. We could read them from a file instead so changes don't need a recompile, but then we'd have to deal with the file being missing or broken. Levels 1 to 3 don't use the book.

Q2: How would you implement a feature that would allow a player to undo his/her last move? What
about an unlimited number of undos?

We would implement undo using the MoveHistory linked list that GameManagement already has. Right now each node only stores the move as text, so we would also store the Move itself (from, to, and promotion choice).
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
