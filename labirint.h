#ifndef LABIRINT_H
#define LABIRINT_H
#include <vector>
#include <string>
class Maze {
private:
    std::vector<std::vector<char>> grid;
    std::pair<int, int> start, exit;
    int rows, cols;
    std::vector<std::pair<int, int>> path;
    bool isValid(int x, int y) const;
    bool isReachable();
public:
    Maze();
    void load(const std::string& filename);
    void save(const std::string& filename) const;
    void generate(int r, int c);
    bool findPath();
    void show() const;
    void showPath() const;
    void play();
};
#endif