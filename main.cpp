#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
using namespace std;

struct Cell {
    int x,y;
};

int main() {
    string filename = "C:\\Users\\StamatinIoan\\CLionProjects\\Graf\\graf2c\\labirint_1.txt";
    ifstream fin(filename);
    vector<string> graf;
    string line;
    while (getline(fin, line)) {
        if (!line.empty()) {
            graf.push_back(line);
        }
    }
    int n = graf.size();
    int m = graf[0].size();

    vector<vector<int>> dist(n, vector<int>(m,-1));
    vector<vector<Cell>> parent(n, vector<Cell>(m,{-1,-1}));
    Cell start,finish;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (graf[i][j] == 'S') {
                start.x = i;
                start.y = j;
            }
            else if (graf[i][j] == 'F') {
                finish.x = i;
                finish.y = j;
            }
        }
    }
    //directii de miscare
    int dx[]={1,-1,0,0};
    int dy[]={0,0,1,-1};
    bool gasit = false;

    queue<Cell> q;
    q.push(start);
    dist[start.x][start.y]=0;

    while (!q.empty()) {
        Cell c = q.front();
        q.pop();

        if (c.x == finish.x && c.y == finish.y) {
            gasit = true;
            break;
        }
        for (int i = 0; i < 4; i++) {
            int nx = c.x + dx[i];
            int ny = c.y + dy[i];
            if (nx>=0 and nx<n and ny>=0 and ny<m and graf[nx][ny]!='1' and dist[nx][ny]==-1) {
                dist[nx][ny] = dist[c.x][c.y] + 1;
                parent[nx][ny]=c;
                q.push({nx,ny});
            }
        }
    }
    if (!gasit) {
        cout<<"Nu exista drum de la S la F!\n";
        return 0;
    }
    Cell c = finish;
    while (!(c.x==start.x and c.y==start.y)) {
        if (graf[c.x][c.y] == ' ')
            graf[c.x][c.y] = '*';
        c=parent[c.x][c.y];
    }
    for (auto& rand:graf) {
        cout<<rand<<endl;
    }
    return 0;
}