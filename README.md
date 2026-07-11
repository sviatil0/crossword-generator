# Crossword Generator (C)

Terminal crossword-puzzle generator written in C for Fundamentals of Computing (CSE 20311, Notre Dame, Fall 2024).

Reads a word list and lays the words out on a grid by matching shared letters. When a word cannot be placed against the current grid, it is skipped and retried on later passes until every placeable word is on the board; unplaceable words are reported. Outputs both the solved grid and a puzzle version with shuffled (anagram) clues, to the terminal and to a file.

Both extra-credit parts implemented: placement-failure diagnostics and multi-pass retry placement.

## Build and run

```
make
./runcrossword words_extended.txt out.txt
```

`words.txt` is a small sample; `words_extended.txt` exercises the retry logic (watch words like OCEAN get skipped and then placed).

## Demo

Output for `words_extended.txt` (Notre Dame themed):

```
Solution: 

-----------------
|...............|
|.......OCEAN...|
|...........O...|
|......COMPUTER.|
|.........R.....|
|.....KEYBOARD..|
|.........G.....|
|FIGHTINGIRISH..|
|.........A.....|
|..NOTREDAME....|
|.........M.....|
|....FUNCTION...|
|.....N.S.N.....|
|.....D.E.G.....|
|...............|
-----------------
Crossword Puzzle:

-----------------
|###############|
|#######     ###|
|########### ###|
|######        #|
|######### #####|
|#####        ##|
|######### #####|
|             ##|
|######### #####|
|##         ####|
|######### #####|
|####        ###|
|##### # # #####|
|##### # # #####|
|###############|
-----------------
Clues: 

row  7, column  0 Across  STHINIGIRGIHF
row  3, column  9 Down    NPORAMGRIGM
row  9, column  2 Across  MAOTEDRNE
row  3, column  6 Across  TOCERUMP
row  5, column  5 Across  EDYARKOB
row 11, column  4 Across  NOCTUIFN
row  1, column  7 Across  ECANO
row 11, column  5 Down    NUD
row 11, column  7 Down    SEC
row  1, column 11 Down    ONT
```

The "Clues" list gives each word's grid position with its letters shuffled (anagram clues); the `#` grid is the blank puzzle handed to the solver, and the letter grid above it is the answer key.
