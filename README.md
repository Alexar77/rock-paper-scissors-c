# Rock Paper Scissors in C

A console game against the computer. The first player to reach 10 wins takes the game, and at the end you see a table with every round. It was one of my first C exercises at Harokopio University of Athens. The code comments are in Greek and the game speaks English.

## Run it

```bash
gcc -Wall -o rock_paper_scissors.out rock_paper_scissors.c
./rock_paper_scissors.out
```

Give your name and a name for the computer, then press `R`, `P` or `S` (capital letters) and Enter in each round.

## Example of the final table

```text
round  you        computer   winner
1      Rock       Scissors   Alex
2      Rock       Rock       tie
3      Rock       Paper      The PC
```

## Changes since the coursework version

- The game had space for only 100 rounds. Ties have no limit, so a long game could write outside its memory. The space now grows when it is needed.
- The last round was missing from the final table.
- The final table now shows who won each round.
- Long names could overflow, and names with spaces were cut. Names can now have up to 255 bytes, with spaces.
- The game no longer runs forever if the input ends early.

Tested with GCC and AddressSanitizer on Linux, including a game with more than 1,500 rounds.

## Author

Alex Aratos
