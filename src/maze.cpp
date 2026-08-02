#include <iostream>
#include <vector>
#include <stack>
#include <random>

using namespace std;

struct Cell {
    int x, y;
    bool visited;
    bool top, bottom, left, right;
};

class Maze {
public:
    int width, height;
    vector<vector<Cell>> grid;

    Maze(int w, int h) : width(w), height(h) {
        grid.resize(height, vector<Cell>(width));
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                grid[y][x] = {x, y, false, true, true, true, true};
            }
        }
    }

    void generate() {
        stack<Cell*> st;
        Cell* current = &grid[0][0];
        current->visited = true;

        random_device rd;
        mt19937 gen(rd());

        while (true) {
            vector<Cell*> neighbors = getUnvisitedNeighbors(*current);
            if (!neighbors.empty()) {
                uniform_int_distribution<> dis(0, neighbors.size() - 1);
                Cell* next = neighbors[dis(gen)];
                removeWall(*current, *next);
                st.push(current);
                current = next;
                current->visited = true;
            } else if (!st.empty()) {
                current = st.top();
                st.pop();
            } else {
                break;
            }
        }
    }

    void display() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                cout << (grid[y][x].top ? "##" : "# ");
            }
            cout << "#\n";
            for (int x = 0; x < width; x++) {
                cout << (grid[y][x].left ? "#" : " ");
                cout << " ";
            }
            cout << "#\n";
        }
        for (int x = 0; x < width; x++) cout << "##";
        cout << "#\n";
    }

private:
    vector<Cell*> getUnvisitedNeighbors(Cell& c) {
        vector<Cell*> neighbors;
        if (c.y > 0 && !grid[c.y - 1][c.x].visited) neighbors.push_back(&grid[c.y - 1][c.x]);
        if (c.y < height - 1 && !grid[c.y + 1][c.x].visited) neighbors.push_back(&grid[c.y + 1][c.x]);
        if (c.x > 0 && !grid[c.y][c.x - 1].visited) neighbors.push_back(&grid[c.y][c.x - 1]);
        if (c.x < width - 1 && !grid[c.y][c.x + 1].visited) neighbors.push_back(&grid[c.y][c.x + 1]);
        return neighbors;
    }

    void removeWall(Cell& a, Cell& b) {
        if (a.x == b.x && a.y == b.y + 1) { a.top = false; b.bottom = false; }
        else if (a.x == b.x && a.y == b.y - 1) { a.bottom = false; b.top = false; }
        else if (a.x == b.x + 1 && a.y == b.y) { a.left = false; b.right = false; }
        else if (a.x == b.x - 1 && a.y == b.y) { a.right = false; b.left = false; }
    }
};

int main() {
    Maze maze(10, 10);
    maze.generate();
    maze.display();
    return 0;
}
