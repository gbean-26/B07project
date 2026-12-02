# Introduction
Our project is a text-based chess game written in C++. Two players, human or computer, play on an 8x8 board in the terminal. The program follows the full rules of chess, including castling, en passant, promotion, check, checkmate and stalemate. It has four computer levels, a setup mode for custom starting positions, scores that carry over between games, and a move history.

This document describes our final design, how it changed since Due Date 1, and how it can handle changes to the specification.

# Overview
The program has four main parts:
- Pieces (Pieces.h and the six piece classes): each piece knows how it moves.
- Board (Board.h, Board.cc): holds the pieces and enforces the rules.
- Players (player.h, human.h, computer.h, stage1.cc to stage4.cc): decide which move to make.
- GameManagement (GameManagement.h/.cc and MoveHistory.h/.cc): reads commands, runs games and keeps score.

Three small structs pass data between them: Position (a square), Move (from, to and a promotion choice) and BoardSetup (a starting layout and who moves first). main.cc only creates a GameManagement and calls run().

One turn works like this. GameManagement reads a line. For "move", it asks the current Player for a Move: a human's move comes from the command itself, and a computer's comes from the function for its level. GameManagement passes the Move to Board::updateBoard(), which checks it with isLegal() and plays it. GameManagement then adds the move to MoveHistory, prints the board, and asks Board whether the next player is in check, checkmated or stalemated.

# UML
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
        #slide(board: Board, from: Position, directions: vector~Position~, captures: bool) vector~Position~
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
        #string colour
        +chooseMove(board: Board) Move*
    }

    class Human {
        -Move pendingMove
        +chooseMove(board: Board) Move
    }

    class Computer {
        -int level
        -mt19937 rng
        -levelOneMove(board: Board) Move
        -levelTwoMove(board: Board) Move
        -levelThreeMove(board: Board) Move
        -levelFourMove(board: Board) Move
        +chooseMove(board: Board) Move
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

    class HistoryNode["MoveHistory::Node (private struct)"] {
        +string text
        +unique_ptr~Node~ next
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

    MoveHistory *-- "0..1" HistoryNode : head
    HistoryNode *-- "0..1" HistoryNode : next
    MoveHistory --> "0..1" HistoryNode : tail, non-owning

    Human "1" *-- "1" Move : pendingMove
    Move "1" *-- "2" Position : from and to

    Board ..> BoardSetup : initializes from
    Board ..> Move : validates and applies
    Pieces ..> Board : reads squares
    Pieces ..> Position : movement coordinates

    Player ..> Board : chooses using board
    Player ..> Move : returns
    GameManagement ..> Move : parses commands
    GameManagement ..> Human : creates and supplies input
    GameManagement ..> Computer : creates with level

```

# Design

### Pieces
Pieces is an abstract base class. It stores the piece's colour, its symbol (uppercase for white, lowercase for black) and whether it has moved.Board stores each piece’s position in its grid, so the piece object does not store a separate position. Each subclass implements two pure virtual functions: possibleMoves() for moves to empty squares and captureMoves() for moves that take an enemy piece. We kept these separate because pawns move and capture differently, and because Board needs both lists anyway. Bishop, Rook and Queen share the slide() helper in Pieces, which walks in each direction until it reaches the edge or another piece. The direction lists are in Directions.h so Pieces and Board use the same ones.

A piece only checks its own movement pattern. It doesn't check whether the move leaves its king in check, since that needs the whole board. Two special moves need some information from the board: Pawn::captureMoves() asks Board::enPassantTarget() for the pawn that just moved two squares, and King::possibleMoves() adds the castling moves when the king and rook haven't moved and the squares between them are empty.

### Board
Board owns an 8x8 grid of unique_ptr<Pieces>, so captured pieces and pieces from old games are deleted automatically. createPiece() turns a symbol like "N" or "q" into the right subclass, and it is the only place that builds pieces (used by initialize(), promotion and the copy constructor).

isLegal() checks a move in steps: both squares are on the board, there is a piece on the from square, the to square is in its possibleMoves() or captureMoves(), the promotion letter is valid, castling doesn't start in or pass through check (castlingAllowed()), and the move doesn't leave the player's own king in check (leavesKingSafe()). leavesKingSafe() temporarily applies the move on the grid, checks whether the king’s square is attacked using isAttacked(), and restores the original position. updateBoard() checks that the piece belongs to the player whose turn it is and calls isLegal() before applying the move. isLegal() itself does not enforce whose turn it is, allowing computer players to evaluate moves for either colour. updateBoard() handles the extra work for en passant (removing the captured pawn), castling (moving the rook) and promotion (replacing the pawn). It returns false for an illegal move so GameManagement can print "Illegal move."

legalMoves() lists every legal move for a colour, with one move for each promotion choice. isCheckmate() and isStalemate() use it, and so do all the computer levels. Board also has a deep copy constructor that recreates every piece and preserves its moved status, the current turn and the en passant target. This lets a computer try moves on a copy without changing the real board. Copy assignment is deleted because the program does not need it.

### Players
Player is an abstract base class with chooseMove(const Board&) and isHuman(). GameManagement stores both players as unique_ptr<Player> and calls chooseMove() through their shared Player interface. For a human, GameManagement parses the move command and passes it to the Human object with setMove(), and chooseMove() returns it. isHuman() tells GameManagement whether "move" needs coordinates. Computer stores its level and a random number generator, and its chooseMove() calls the function for its level.

### Computer levels
Each computer level has its own file (stage1.cc to stage4.cc) and Computer::chooseMove() calls the function for its level. Later levels reuse functions from earlier ones, like isCapture() from stage 2 and pieceValue() from stage 3.

Level 1 picks a random piece that can move, then a random legal move for that piece.

Level 2 picks a random move out of the moves that capture or give check. If there are none, it plays like level 1.

Level 3 uses a DFS (depth-first search) that goes 2 moves deep. For each of its moves, it tries every reply the opponent has and assumes the opponent plays their best one (minimax). Positions are scored by material: pawn = 1, knight and bishop = 3, rook = 5, queen = 9. Checkmate is worth more than any material and stalemate is 0. This is enough for it to take free pieces and stop leaving its own pieces hanging. If moves are tied, it prefers checks, otherwise it picks randomly.

Level 4 first checks the opening book (see Q1). If the position isn't in the book, it uses the same DFS as level 3 but goes 4 moves deep, with alpha-beta pruning added. Alpha-beta gives the same answer as the normal DFS, but it stops searching a move once it knows that move is worse than one it already found, so it's fast enough to go deeper. We sort captures to the front so it can skip more moves early. A move takes about 0.2 seconds on average.

Level 4's score is also material, but counted in 1/20 of a pawn so we could add an endgame bonus. When one side is up by about a rook or more and the other side has little left, the winning side gets points for pushing the other king to the edge or corner and for bringing its own king closer. Without this, level 4 couldn't finish easy endgames like king and queen against king, because every quiet move scored the same. The bonus is always less than a pawn, so it never gives up material for it. With 3 pieces or fewer on the board, it searches 6 moves deep instead of 4, since the last part of these mates needs a quiet move that depth 4 can't see. We tried allowing 4 pieces too, but some moves took several seconds.

In our testing, level 4 beat level 3 in 47 of 48 games and checkmated in all 100 endgame positions we tried. It still only looks at material, so it doesn't understand things like piece placement or pawn structure, and since it stops at a fixed depth it can miss a capture that happens right after the end of the search.

### Game management and move history
GameManagement runs the main loop in run(). It reads one line at a time and handles game, move, resign, setup and history. It checks command syntax, including the number of words, coordinates between a1 and h8, promotion letters and player types. It passes parsed moves to Board, which checks their legality. In setup mode, commands go to handleSetup(), which updates a BoardSetup and redisplays the board after placing or removing pieces. "done" checks that there is one king of each colour, no pawns on the first or last row, and no king in check. Scores are doubles so a draw can give 0.5 to each player, and printScore() prints the final score when input ends.

MoveHistory is a singly linked list whose nodes are owned through unique_ptr, with a non-owning tail pointer so adding a move doesn't need to walk the list. GameManagement adds a line like "White: e2-e4" after every successful move and clears the list when a new game starts. Rejected moves are not recorded. The history uses coordinate notation rather than standard algebraic notation.

### Testing
The tests folder has 7 input files with expected outputs (check and resign, checkmate, castling, en passant, promotion, stalemate and setup validation), which runSuite.sh runs and compares. Since the computer moves are random, computer_smoke.sh plays many computer vs computer games and only checks that the program never crashes, hangs or makes an illegal move. We also ran the tests with AddressSanitizer to check for memory errors and leaks.

### Changes from Due Date 1
Our Due Date 1 UML had the same main classes. Most changes came from details we found while implementing:
- King::isInCheck() became Board::isInCheck(colour), because finding a check needs every enemy piece, and only Board has them all. Board also got isAttacked(), which castling uses too.
- We planned a hasMove() function on only Rook and King for castling. It moved into Pieces as hasMoved() and setMoved(), so Board can mark any piece after it moves.
- updateBoard() returns bool instead of void, so GameManagement knows when a move was rejected.
- The grid changed from raw Pieces* to unique_ptr<Pieces>, and the players are stored as unique_ptr<Player>.
- Pieces got the slide() helper and Directions.h, and Position got +, += and inBounds(), so the same loops aren't repeated in every piece.
- Board got legalMoves(), getPieceAt(), whoseTurn(), enPassantTarget() and a copy constructor, which the computer levels need.
- Player got isHuman(), Human got setMove(), and Computer got a level and a random number generator. The move-choosing code for each level went into its own file (stage1.cc to stage4.cc) instead of inside Computer.
- We added MoveHistory as an extra feature.
- Most GameManagement functions became private, since only run() is called from outside.

Our plan of attack mostly held. Gyungbin wrote most of the Pieces classes and Board, Jayden wrote GameManagement and MoveHistory, and Isaac wrote the Player classes and the computer levels. In our plan all three of us were going to share the Pieces classes and Board. The pieces were done on Nov 24 and Board on Nov 25, which was on time, and levels 1 to 3 were done by Nov 29 as planned. Level 4 took until Dec 1, so we had less time left for reviewing than we planned.

### Design patterns
We didn't build the program around formal design patterns, but a few parts follow common ones:
- Factory: Board::createPiece() is the only place that creates pieces, from a symbol. Nothing else needs to know the six piece classes.
- Strategy: from GameManagement's side, Player works like a strategy. GameManagement holds a Player and calls chooseMove(), and the way the move is chosen depends on which subclass startGame() created (Human or Computer at some level).
- The Pieces hierarchy uses polymorphism, every piece overrides possibleMoves() and captureMoves(), so Board treats all pieces the same way.

### Cohesion and coupling
Each part has one job, so cohesion is high:
- each piece class only knows its own movement,
- Board only knows the position and the rules,
- Player classes only choose moves, and each stage file only has the logic for one level,
- GameManagement only handles commands, the flow of a game and the scores,
- MoveHistory only stores and prints moves.

Coupling is low in most places. Classes mostly talk through the small structs Position, Move and BoardSetup instead of through each other's data. Pieces and Players only get a const Board&, so they can read the board but never change it, and they only use a few of its public functions (getPieceAt(), enPassantTarget(), legalMoves() and isLegal()). The headers use forward declarations (class Board; in player.h, Pieces.h and the stage headers), so most files don't depend on Board.h.

There are a few places where coupling is higher than we would like:
- Board::isAttacked() has its own rules for how knights, sliding pieces, kings and pawns attack, instead of asking each piece. It is faster, but a new piece type would need a change there too.
- GameManagement casts the current Player to Human to call setMove(). A cleaner way would be a virtual function in Player for passing in the user's input.
- Colours are the strings "white" and "black" everywhere. A typo would still compile, so an enum would be safer.
- The board size 8 is written in many loops and in inBounds().

# Resilience to Change
The most likely changes to a chess program are new pieces, rule changes, new input formats, new kinds of players, a different display, and new features like undo. Here is how our design handles each one and what would need to change.

New or changed pieces. A new piece only needs a new Pieces subclass with possibleMoves() and captureMoves(), one more case in Board::createPiece(), and its letter added to the valid letters for setup and promotion in GameManagement and Board::isLegal(). If it slides like a bishop, rook or queen, it can reuse slide() with a new list in Directions.h, so a piece that moves like both a rook and a knight would only be a few lines. The other place to update is Board::isAttacked(), which has its own attack rules (see coupling above). We could remove that by having isAttacked() use each enemy piece's captureMoves(), at the cost of some speed.

Rule changes. All the legality checks are in Board::isLegal() and Board::legalMoves(), and all the effects of a move are in updateBoard(). For example, a rule that pawns can't move two squares on their first move would only change Pawn::possibleMoves(). Because legalMoves() is used for checkmate, stalemate and every computer level, a rule change there is picked up everywhere at once. Draws by threefold repetition or the 50-move rule would need Board to remember past positions or count moves. The position key we already build for the opening book (positionKey() in stage4.cc) could be reused to count repeated positions.

Input syntax. All the parsing is in GameManagement::run() and handleSetup(), which turn text into a Move or a change to the setup. Board and the players never see the text. Supporting standard algebraic notation like "Nf3" would mean writing one function that converts it into a Move, using Board::legalMoves() to find which piece can reach the square. Nothing else would change. This is also why accepting both "computer1" and "computer[1]" only took a few lines in PlayerType().

New computer levels. Each level is a function in its own file, and Computer::chooseMove() picks one with a switch. A level 5 would be a new stage5.cc with a stageFiveMove() function, one more case in the switch, and raising the limit of 4 in PlayerType(). The levels are built from shared functions (isCapture(), pieceValue(), dfsScore(), alphaBetaScore()), so a new level can reuse them. The search depths and score values are constants at the top of stage3.cc and stage4.cc, so they can be tuned without touching the search itself. The opening book is dat,: adding an opening is adding one line to OPENING_LINES in stage4.cc.

New kinds of players. A player over a network, for example, would be a new Player subclass with its own chooseMove(). GameManagement only uses the Player interface, apart from the cast to Human mentioned above.

Display. The board is only printed in Board::print(), and the messages are printed by GameManagement. A graphical display would replace print() or be called next to it, from GameManagement::handleMoves(), which is the one place that runs after every successful move. If we needed text and graphics at the same time, the Observer pattern would be a good fit, each display would register with the game and get notified after every move.

Undo and history. MoveHistory and the Board copy constructor make undo easy to add (see Q2). Storing the Move in each history node would also let us replay a game or save it to a file.

Bigger boards and more players. This is the hardest change for our design, because the 8x8 size and the two colours are written in many places (see Q3). We would first replace the 8s with a constant and change inBounds(), then replace the colour strings with something that allows more than two players.

Recompiling. The Makefile tracks header dependencies (-MMD), and most headers only forward-declare Board, so changing one .cc file only recompiles that file. For example, changing level 4 only recompiles stage4.cc. Changing Board.h recompiles only the files that include it.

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

We would implement undo using the MoveHistory linked list that GameManagement already has. Right now each node only stores the move as text, so we would also store the Move itself (from, to, and promotion choice). This is different from Due Date 1, when we planned to add a new linked list just for undo.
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
Additionally, move validations and checks will now need to check attacks from all players. Checkmates and stalemates will only eliminate one player and not instantly end the game. 
Lastly, setup commands and validation would also be extended to handle four colours, four kings, and the new starting positions.

This answer is the same as on Due Date 1. The main work would be the 8x8 size and the two colours, which are written in many places (see Resilience to Change).

# Extra Credit Features
Move history. The history command prints every move of the current game, for example "1. White: e2-e4", including computer moves and promotions ("a7-a8=Q"). It is stored in MoveHistory (MoveHistory.h/.cc), a linked list made of unique_ptr nodes. This was one of the suggested extra features in the project specification. It doesn't affect anything else, so the program plays exactly the same if history is never used.

Opening book. Level 4 plays standard openings from a book of 24 openings, which is our implementation of Q1. The details are in our answer to Q1.

No manual memory management. The program uses smart pointers and vectors for everything, and there is no new or delete anywhere in the code. Board owns its pieces with unique_ptr, GameManagement owns the players with unique_ptr, and MoveHistory's nodes are unique_ptr too. The only raw pointers don't own anything: the pointer returned by getPieceAt(), the pointer to the current player, and MoveHistory's tail pointer. We checked for leaks by running the test suite and games at every computer level with AddressSanitizer's leak checker, and it found no leaks.

# Final Questions
1. What lessons did this project teach you about developing software in teams?

Agreeing on the small shared structs (Position, Move and BoardSetup) and the header files early was what let us work at the same time. Jayden could write GameManagement while Board was still being written, because both used the same Move struct, and the computer levels only needed Board::legalMoves() and the copy constructor.

We also learned to be careful with Git. Working on our own branches and merging through pull requests worked well. When we didn't, we had problems, a branch merged over other changes, a force push to main, and a branch started from an old copy of main that almost brought back old code. Pulling before starting work and never force pushing a shared branch would have avoided all of these.

Finally, we used different systems (Windows with WSL, and Mac), and some problems only showed up on one of them, like line endings in shell scripts and missing headers on Mac. Having shared tests that everyone could run helped us catch when one person's change broke something for someone else.

2. What would you have done differently if you had the chance to start over?

We would use an enum for colours instead of strings, and make Board::isAttacked() use the pieces' own captureMoves() so piece rules are only written once. We would also plan what the computer players need from Board (the copy constructor and legalMoves()) during the design instead of adding it later. For the process, we would protect the main branch from force pushes from the start, write tests for each piece as soon as it was done, and leave more time at the end for level 4 and this document.

We would also let the computer levels play and undo moves on one board instead of copying it. Board's move legality check does this on a small scale, but the computer levels don't. For every position they search, they copy the whole Board and call updateBoard() on the copy, which creates every piece again on the heap. A better design would involve updatedBoard() return a small record of what it changed, and add an undoMove() that uses such record to restore the board. This is harder to get right than copying, because every special move has to be undone exactly. However, it would haved made the move search for computers much faster.

# Conclusion
We finished all the required features, the full rules of chess, human and computer players with four levels, setup mode and scoring, plus a move history, an opening book and memory management with only smart pointers. Splitting the program into pieces, the board, players and game management let the three of us work in parallel, and most changes to the specification would only affect one of those parts.
