#include "labirint.h"
#include <iostream>
using namespace std;

int main() {
    Maze maze;
    int choice;
    
    cout << "=== ЛАБИРИНТ ===\n";
    do {
        cout << "\n1. Загрузить\n2. Сохранить\n3. Сгенерировать\n";
        cout << "4. Показать\n5. Найти путь\n6. Играть\n0. Выход\nВыбор: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                string f; cout << "Имя файла: "; cin >> f;
                maze.load(f); break;
            }
            case 2: {
                string f; cout << "Имя файла: "; cin >> f;
                maze.save(f); break;
            }
            case 3: {
                int r, c; cout << "Строки и столбцы: "; cin >> r >> c;
                maze.generate(r, c); break;
            }
            case 4: maze.show(); break;
            case 5: 
                if (maze.findPath()) maze.showPath();
                break;
            case 6: maze.play(); break;
            case 0: cout << "Выход\n"; break;
            default: cout << "Неверный выбор\n";
        }
    } while (choice != 0);
    
    return 0;
}