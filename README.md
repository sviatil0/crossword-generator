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
