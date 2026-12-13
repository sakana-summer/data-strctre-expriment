#include <iostream>
#include <iomanip>
#include <queue>
using namespace std;

const int N = 6;
const int INF = 9999;
char vexs[N] = { 'A', 'B', 'C', 'D', 'E', 'F' };
int arcs[N][N];
bool visited[N];

void Task1() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            arcs[i][j] = (i == j) ? 0 : INF;

    arcs[0][1] = arcs[1][0] = 20;
    arcs[0][4] = arcs[4][0] = 51;
    arcs[1][2] = arcs[2][1] = 85;
    arcs[1][3] = arcs[3][1] = 21;
    arcs[2][3] = arcs[3][2] = 66;
    arcs[2][5] = arcs[5][2] = 37;
    arcs[3][4] = arcs[4][3] = 26;
    arcs[4][5] = arcs[5][4] = 43;
    cout << "Task 1: Graph Created." << endl;
}

void Task2() {
    cout << "\nTask 2: Adjacency Matrix" << endl;
    cout << "  ";
    for (int i = 0; i < N; i++) cout << setw(5) << vexs[i];
    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << vexs[i] << " ";
        for (int j = 0; j < N; j++) {
            if (arcs[i][j] == INF) cout << setw(5) << "INF";
            else cout << setw(5) << arcs[i][j];
        }
        cout << endl;
    }
}

void DFS(int v) {
    visited[v] = true;
    cout << vexs[v] << " ";
    for (int j = 0; j < N; j++) {
        if (arcs[v][j] != INF && arcs[v][j] != 0 && !visited[j]) {
            DFS(j);
        }
    }
}

void Task3() {
    cout << "\nTask 3: DFS Result: ";
    for (int i = 0; i < N; i++) visited[i] = false;
    DFS(0);
    cout << endl;
}

void Task4() {
    cout << "\nTask 4: BFS Result: ";
    for (int i = 0; i < N; i++) visited[i] = false;

    queue<int> q;
    q.push(0);
    visited[0] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << vexs[u] << " ";

        for (int j = 0; j < N; j++) {
            if (arcs[u][j] != INF && arcs[u][j] != 0 && !visited[j]) {
                visited[j] = true;
                q.push(j);
            }
        }
    }
    cout << endl;
}

int main() {
    Task1();
    Task2();
    Task3();
    Task4();
    return 0;
}