# Terminal Minesweeper

A classic Minesweeper game that runs in your terminal!

## Features
- Customizable board size
- Customizable number of bombs
- Flag cells you think contain bombs
- Auto-reveal empty cells
- Win/lose detection

## How to Compile

```bash
g++ -o minesweeper minesweeper.cpp -std=c++17
```

## How to Run

```bash
./minesweeper
```

## How to Play

1. When you start the game, enter the board size (e.g., 8 for an 8x8 grid)
2. Enter the number of bombs you want

### Game Controls

- `r x y` - Reveal the cell at row x, column y
- `f x y` - Flag/unflag the cell at row x, column y
- `q` - Quit the game

### Symbols

- `.` - Hidden cell
- `F` - Flagged cell (you think it's a bomb)
- `*` - Bomb (shown after game over)
- `0-8` - Number of adjacent bombs
- ` ` (blank) - No adjacent bombs

### Goal

Reveal all cells that don't contain bombs without hitting any bombs!

## Example Game Session

```
Welcome to Minesweeper!
Enter board size (e.g., 8 for 8x8): 5
Enter number of bombs: 3

  MINESWEEPER
  Bombs: 3

      0  1  2  3  4
   +---------------
  0| .  .  .  .  . 
  1| .  .  .  .  . 
  2| .  .  .  .  . 
  3| .  .  .  .  . 
  4| .  .  .  .  . 

Commands:
  r x y - Reveal cell at (x, y)
  f x y - Flag/unflag cell at (x, y)
  q - Quit

Enter command: r 0 0
```

## Tips

- Start by revealing a corner or edge cell
- Use flags to mark cells you know contain bombs
- Numbers tell you how many bombs are adjacent (including diagonals)
- If you reveal a cell with 0 adjacent bombs, all surrounding cells will auto-reveal

## Notes

- On Windows, change `system("clear")` to `system("cls")` in the code
- The game uses `<bits/stdc++.h>` which is a non-standard header (works on most compilers)

Enjoy playing!
