#include <bits/stdc++.h>
using namespace std;

double ep = 1e-6;
vector<vector<double>> grid;
vector<vector<double>> dice_path; // UFRBLD order
vector<int> moves; // k = -2, -1, 0, 1
vector<char> directions = {'L', 'U', 'R', 'D'};

vector<double> tip(vector<double> dice, int k) {
    vector<int> ordering;
    switch (k) {
        case -2:
            ordering = {2, 1, 5, 3, 0, 4};
            break;
        case -1:
            ordering = {1, 5, 2, 0, 4, 3};
            break;
        case 0:
            ordering = {4, 1, 0, 3, 5, 2};
            break;
        case 1:
            ordering = {3, 0, 2, 5, 4, 1};
            break;
    }
    vector<double> new_dice(6);
    for (int i = 0; i < 6; i++) new_dice[i] = dice[ordering[i]];
    return new_dice;
}

bool dfs(int x, int y) {
    if (x == 0 && y == 5) {
        return true;
    }
    for (int k = -2; k < 2; k++) {
        int dx = k % 2, dy = (k + 1) % 2;
        if (x + dx < 0 || x + dx >= 6 || y + dy < 0 || y + dy >= 6) continue;
        dice_path.push_back(tip(dice_path.back(), k));
        moves.push_back(k);
        
        double target = (grid[x + dx][y + dy] - grid[x][y]) / (dice_path.size() - 1);
        if (dice_path.back()[0] == 0) {
            dice_path.back()[0] = target;
        }
        else if (abs(dice_path.back()[0] - target) > ep) {
            dice_path.pop_back();
            moves.pop_back();
            continue;
        }
        bool win = dfs(x + dx, y + dy);
        if (win) return true;
        
        dice_path.pop_back();
        moves.pop_back();
    }
    
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    grid = {
        {57, 33, 132, 268, 492, 732},
        {81, 123, 240, 443, 353, 508},
        {186, 42, 195, 704, 452, 228},
        {-7, 2, 357, 452, 317, 395},
        {5, 23, -4, 592, 445, 620},
        {0, 77, 32, 403, 337, 452},
    };
    vector<double> dice(6, 0);
    dice_path.push_back(dice);
    bool found = dfs(5, 0);
    
    if (found) {
        vector<vector<bool>> visited(6, vector<bool>(6, false));
        visited[5][0] = true;
        int x = 5, y = 0;
        
        cout << "MOVES: " << endl;
        for (int i = 0; i < moves.size(); i++) {
            cout << directions[moves[i] + 2] << " ";
            x += moves[i] % 2;
            y += (moves[i] + 1) % 2;
            visited[x][y] = true;
        }
        cout << endl << endl;
        
        cout << "FINAL DICE: " << endl;
        string sides = "UFRBLD";
        for (int i = 0; i < 6; i++) {
            cout << sides[i] << " | " << dice_path.back()[i] << endl;
        }
        cout << endl;
        
        int ans = 0;
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++) {
                if (!visited[i][j]) ans += grid[i][j];
            }
        }
        cout << "ANSWER: " << ans << endl;
    }
    else {
        cout << "RIP BOZO" << endl;
    }
    
    return 0;
}