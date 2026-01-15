#include "labirint.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
using namespace std;

Maze::Maze() : rows(0), cols(0) { 
    srand(time(nullptr)); 
}

bool Maze::isValid(int x, int y) const { 
    return x >= 0 && x < rows && y >= 0 && y < cols; 
}

bool Maze::isReachable() {
    if (!isValid(start.first, start.second) || !isValid(exit.first, exit.second)) 
        return false;
    
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int, int>> q;
    int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
    
    visited[start.first][start.second] = true;
    q.push(start);
    
    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        
        if (x == exit.first && y == exit.second) return true;
        
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (isValid(nx, ny) && !visited[nx][ny] && 
                (grid[nx][ny] == '.' || grid[nx][ny] == 'E')) {
                visited[nx][ny] = true;
                q.push(make_pair(nx, ny));
            }
        }
    }
    return false;
}

void Maze::load(const string& filename) {
    ifstream f(filename);
    if (!f) { 
        cout << "Ошибка открытия файла\n"; 
        return; 
    }
    grid.clear();
    string line;
    int r = 0;
    while (getline(f, line)) {
        vector<char> row;
        for (size_t c = 0; c < line.size(); c++) {
            row.push_back(line[c]);
            if (line[c] == 'S') start = make_pair(r, (int)c);
            else if (line[c] == 'E') exit = make_pair(r, (int)c);
        }
        grid.push_back(row);
        r++;
    }
    rows = (int)grid.size();
    cols = rows > 0 ? (int)grid[0].size() : 0;
    cout << "Загружен лабиринт " << rows << "x" << cols << endl;
}

void Maze::save(const string& filename) const {
    ofstream f(filename);
    for (auto& row : grid) {
        for (char c : row) f << c;
        f << '\n';
    }
    cout << "Сохранено в " << filename << endl;
}

void Maze::generate(int r, int c) {
    if (r < 5 || c < 5) { 
        cout << "Минимум 5x5\n"; 
        return; 
    }
    
    int attempts = 0;
    const int MAX_ATTEMPTS = 20;
    
    // Генератор случайных чисел
    mt19937 gen(time(nullptr));
    uniform_int_distribution<> dis(0, 99);
    
    do {
        rows = r; 
        cols = c;
        grid.resize(r, vector<char>(c, '.'));
        
        // Генерируем лабиринт
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                // 25% вероятность стен
                if (dis(gen) < 25) {
                    grid[i][j] = '#';
                } else {
                    grid[i][j] = '.';
                }
            }
        }
        
        // Границы - стены
        for (int i = 0; i < r; i++) {
            grid[i][0] = '#';
            grid[i][c-1] = '#';
        }
        for (int j = 0; j < c; j++) {
            grid[0][j] = '#';
            grid[r-1][j] = '#';
        }
        
        // Простые позиции для старта и выхода
        start = make_pair(1, 1);
        exit = make_pair(r-2, c-2);
        
        // Гарантируем, что старт и выход свободны
        grid[start.first][start.second] = 'S';
        grid[exit.first][exit.second] = 'E';
        
        // Гарантируем проходимость вокруг старта и выхода
        int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
        for (int d = 0; d < 4; d++) {
            int nx = start.first + dx[d], ny = start.second + dy[d];
            if (isValid(nx, ny) && grid[nx][ny] != 'S' && grid[nx][ny] != 'E') 
                grid[nx][ny] = '.';
            
            nx = exit.first + dx[d]; 
            ny = exit.second + dy[d];
            if (isValid(nx, ny) && grid[nx][ny] != 'S' && grid[nx][ny] != 'E') 
                grid[nx][ny] = '.';
        }
        
        attempts++;
        if (attempts > MAX_ATTEMPTS) {
            // Создаем простой гарантированно проходимый лабиринт
            grid = vector<vector<char>>(r, vector<char>(c, '#'));
            for (int i = 1; i < r-1; i++) {
                for (int j = 1; j < c-1; j++) {
                    grid[i][j] = '.';
                }
            }
            
            start = make_pair(1, 1); 
            exit = make_pair(r-2, c-2);
            grid[1][1] = 'S'; 
            grid[r-2][c-2] = 'E';
            break;
        }
        
    } while (!isReachable());
    
    cout << "Сгенерирован проходимый лабиринт " << r << "x" << c;
    cout << " (попыток: " << attempts << ")\n";
}

bool Maze::findPath() {
    if (!isReachable()) {
        cout << "Выход недостижим!\n";
        return false;
    }
    
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;
    int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
    
    dist[start.first][start.second] = 0;
    q.push(start);
    
    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        
        if (x == exit.first && y == exit.second) {
            path.clear();
            pair<int, int> cur = exit;
            while (cur != start) {
                path.push_back(cur);
                bool found = false;
                for (int d = 0; d < 4 && !found; d++) {
                    int nx = cur.first + dx[d], ny = cur.second + dy[d];
                    if (isValid(nx, ny) && dist[nx][ny] == dist[cur.first][cur.second] - 1) {
                        cur = make_pair(nx, ny); 
                        found = true;
                    }
                }
                if (!found) break;
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            cout << "Путь найден! Длина: " << path.size()-1 << endl;
            return true;
        }
        
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (isValid(nx, ny) && dist[nx][ny] == -1 && 
                (grid[nx][ny] == '.' || grid[nx][ny] == 'E')) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push(make_pair(nx, ny));
            }
        }
    }
    
    cout << "Путь не найден!\n";
    return false;
}

void Maze::show() const {
    if (grid.empty()) {
        cout << "Лабиринт пуст!\n";
        return;
    }
    
    cout << '\n';
    for (auto& row : grid) {
        for (char c : row) cout << c << ' ';
        cout << '\n';
    }
    cout << "Старт(S): (" << start.first << "," << start.second << ") ";
    cout << "Выход(E): (" << exit.first << "," << exit.second << ")\n";
}

void Maze::showPath() const {
    if (path.empty()) { 
        cout << "Сначала найдите путь!\n"; 
        return; 
    }
    auto disp = grid;
    for (size_t i = 1; i < path.size() - 1; i++) {
        int x = path[i].first, y = path[i].second;
        if (disp[x][y] != 'S' && disp[x][y] != 'E') disp[x][y] = '*';
    }
    cout << "\nПуть отмечен *:\n";
    for (auto& row : disp) {
        for (char c : row) cout << c << ' ';
        cout << '\n';
    }
    cout << endl;
}

void Maze::play() {
    cout << "\n=== ИГРА ===\nУправление: WASD, Q - выход\n";
    
    if (!isReachable()) {
        cout << "Выход недостижим! Игра невозможна.\n";
        return;
    }
    
    // Копия лабиринта для игры
    auto gameGrid = grid;
    auto playerPos = start;
    int steps = 0;
    char move;
    
    while (true) {
        // Показываем текущее состояние
        cout << '\n';
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == playerPos.first && j == playerPos.second) {
                    cout << 'P' << ' ';
                } else {
                    cout << gameGrid[i][j] << ' ';
                }
            }
            cout << '\n';
        }
        
        cout << "Шаг " << steps << ". Ход (WASD/Q): ";
        cin >> move;
        move = tolower(move);
        
        if (move == 'q') {
            cout << "Выход из игры.\n";
            break;
        }
        
        int dx = 0, dy = 0;
        if (move == 'w') dx = -1;
        else if (move == 's') dx = 1;
        else if (move == 'a') dy = -1;
        else if (move == 'd') dy = 1;
        else {
            cout << "Неверная команда!\n";
            continue;
        }
        
        int nx = playerPos.first + dx;
        int ny = playerPos.second + dy;
        
        if (!isValid(nx, ny) || gameGrid[nx][ny] == '#') {
            cout << "Нельзя туда!\n";
            continue;
        }
        
        playerPos = make_pair(nx, ny);
        steps++;
        
        if (playerPos.first == exit.first && playerPos.second == exit.second) {
            cout << '\n';
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    if (i == playerPos.first && j == playerPos.second) {
                        cout << 'P' << ' ';
                    } else {
                        cout << gameGrid[i][j] << ' ';
                    }
                }
                cout << '\n';
            }
            cout << "\nПОБЕДА! Достигли выхода за " << steps << " шагов!\n";
            break;
        }
    }
}