#include <bits/stdc++.h>
using namespace std;

class Minesweeper {
private:
    int n;
    int num_bombs;
    vector<vector<int>> board;        // -1 for bomb, 0-8 for count
    vector<vector<bool>> revealed;    // true if cell is revealed
    vector<vector<bool>> flagged;     // true if cell is flagged
    bool game_over;
    bool won;
    
    // directions for 8 neighbors
    int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    
    bool isValid(int x, int y) {
        return x >= 0 && x < n && y >= 0 && y < n;
    }
    
    void placeBombs() {
        srand(time(0));
        int bombs_placed = 0;
        
        while (bombs_placed < num_bombs) {
            int x = rand() % n;
            int y = rand() % n;
            
            if (board[x][y] != -1) {
                board[x][y] = -1;
                bombs_placed++;
            }
        }
    }
    
    void calculateNumbers() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == -1) continue;
                
                int count = 0;
                for (int k = 0; k < 8; k++) {
                    int ni = i + dx[k];
                    int nj = j + dy[k];
                    
                    if (isValid(ni, nj) && board[ni][nj] == -1) {
                        count++;
                    }
                }
                board[i][j] = count;
            }
        }
    }
    
    void revealCell(int x, int y) {
        if (!isValid(x, y) || revealed[x][y] || flagged[x][y]) return;
        
        revealed[x][y] = true;
        
        if (board[x][y] == -1) {
            game_over = true;
            return;
        }
        
        if (board[x][y] == 0) {
            for (int k = 0; k < 8; k++) {
                int ni = x + dx[k];
                int nj = y + dy[k];
                revealCell(ni, nj);
            }
        }
    }
    
    bool checkWin() {
        int revealed_count = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (revealed[i][j]) revealed_count++;
            }
        }
        return revealed_count == (n * n - num_bombs);
    }
    
public:
    Minesweeper(int size, int bombs) {
        n = size;
        num_bombs = bombs;
        board.resize(n, vector<int>(n, 0));
        revealed.resize(n, vector<bool>(n, false));
        flagged.resize(n, vector<bool>(n, false));
        game_over = false;
        won = false;
        
        placeBombs();
        calculateNumbers();
    }
    
    void display() {
        system("clear");  
        
        cout << "\n  MINESWEEPER\n";
        cout << "  Bombs: " << num_bombs << "\n\n";
        
                cout << "    ";
        for (int j = 0; j < n; j++) {
            cout << setw(3) << j;
        }
        cout << "\n";
        
        cout << "   +";
        for (int j = 0; j < n; j++) cout << "---";
        cout << "\n";
        
        for (int i = 0; i < n; i++) {
            cout << setw(3) << i << "|";
            for (int j = 0; j < n; j++) {
                if (flagged[i][j]) {
                    cout << " F ";
                } else if (!revealed[i][j]) {
                    cout << " . ";
                } else if (board[i][j] == -1) {
                    cout << " * ";
                } else if (board[i][j] == 0) {
                    cout << "   ";
                } else {
                    cout << " " << board[i][j] << " ";
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    void displayAll() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                revealed[i][j] = true;
            }
        }
        display();
    }
    
    void play() {
        while (!game_over && !won) {
            display();
            
            cout << "Commands:\n";
            cout << "  r x y - Reveal cell at (x, y)\n";
            cout << "  f x y - Flag/unflag cell at (x, y)\n";
            cout << "  q - Quit\n\n";
            cout << "Enter command: ";
            
            char command;
            cin >> command;
            
            if (command == 'q' || command == 'Q') {
                cout << "\nThanks for playing!\n";
                break;
            }
            
            int x, y;
            cin >> x >> y;
            
            if (!isValid(x, y)) {
                cout << "Invalid coordinates! Press Enter to continue...";
                cin.ignore();
                cin.get();
                continue;
            }
            
            if (command == 'r' || command == 'R') {
                revealCell(x, y);
            } else if (command == 'f' || command == 'F') {
                if (!revealed[x][y]) {
                    flagged[x][y] = !flagged[x][y];
                }
            }
            if (checkWin()) {
                won = true;
            }
        }
        
        displayAll();
        
        if (game_over) {
            cout << "\nBOOM! You hit a bomb! Game Over!\n\n";
        } else if (won) {
            cout << "\nCongratulations! You won!\n\n";
        }
    }
};

int main() {
    cout << "Welcome to Minesweeper!\n";
    cout << "Enter board size (e.g., 8 for 8x8): ";
    int n;
    cin >> n;
    
    cout << "Enter number of bombs: ";
    int bombs;
    cin >> bombs;
    
    if (bombs >= n * n) {
        cout << "Too many bombs! Setting to " << (n * n - 1) << "\n";
        bombs = n * n - 1;
    }
    
    Minesweeper game(n, bombs);
    game.play();
    
    return 0;
}
