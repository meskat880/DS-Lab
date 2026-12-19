#include <stdio.h>
#include <stdbool.h>

#define MAX_VERTICES 101

int graph[MAX_VERTICES][MAX_VERTICES];
int visited[MAX_VERTICES]; // 0 = unvisited, 1 = visiting, 2 = finished
int parent[MAX_VERTICES], level[MAX_VERTICES];
int discovery[MAX_VERTICES], finishing[MAX_VERTICES];
int dfsOrder[MAX_VERTICES], edges[10000][2];
int vertexCount, timer = 0, orderCount = 0, dfsTrees = 0;
bool isDAG = true;

int stack[MAX_VERTICES];
int top = -1;

bool isStackEmpty(void) { return top == -1; }
void push(int value) { stack[++top] = value; }
int pop(void) { return stack[top--]; }

void initializeGraph(int vertices) {
    vertexCount = vertices;
    for (int i = 1; i <= vertexCount; ++i) {
        visited[i] = 0;
        parent[i] = -1;
        level[i] = 0;
        for (int j = 1; j <= vertexCount; ++j) {
            graph[i][j] = 0;
        }
    }
}

void addEdge(int source, int destination) {
    graph[source][destination] = 1;
}

void dfs(int current) {
    visited[current] = 1;
    discovery[current] = ++timer;
    dfsOrder[orderCount++] = current;

    for (int neighbor = 1; neighbor <= vertexCount; ++neighbor) {
        if (graph[current][neighbor] == 1) {
            if (visited[neighbor] == 0) {
                parent[neighbor] = current;
                level[neighbor] = level[current] + 1;
                dfs(neighbor);
            } else if (visited[neighbor] == 1) {
                isDAG = false;
            }
        }
    }

    visited[current] = 2;
    finishing[current] = ++timer;
    push(current);
}

void printPath(int v) {
    if (parent[v] != -1) printPath(parent[v]);
    printf(" %d", v);
}

int main(void) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) return 1;

    int vertices, edgeCount, src, dest;
    fscanf(file, "%d %d", &vertices, &edgeCount);
    initializeGraph(vertices);

    for (int i = 0; i < edgeCount; ++i) {
        fscanf(file, "%d %d", &edges[i][0], &edges[i][1]);
        addEdge(edges[i][0], edges[i][1]);
    }
    fscanf(file, "%d %d", &src, &dest);
    fclose(file);

    for (int i = 0; i <= vertexCount; ++i) {
        int start = (i == 0) ? src : i;
        if (visited[start] == 0) {
            dfsTrees++;
            dfs(start);
        }
    }

    printf("DFS:");
    for (int i = 0; i < orderCount; ++i) printf(" %d", dfsOrder[i]);

    printf("\n\nVertex\tParent\tLevel\tDiscovery\tFinishing\n");
    for (int i = 1; i <= vertexCount; ++i) {
        printf("%d\t%d\t%d\t%d\t\t%d\n", i, parent[i], level[i], discovery[i], finishing[i]);
    }

    printf("Path:");
    if (discovery[src] <= discovery[dest] && finishing[dest] <= finishing[src]) printPath(dest);
    else printf(" Not Found");

    printf("\nDFS Trees: %d\n\nEdge Classification:\n", dfsTrees);
    for (int i = 0; i < edgeCount; ++i) {
        int u = edges[i][0], v = edges[i][1];
        if (parent[v] == u) printf("%d -> %d: Tree\n", u, v);
        else if (discovery[v] <= discovery[u] && finishing[u] <= finishing[v]) printf("%d -> %d: Back\n", u, v);
        else if (discovery[u] < discovery[v] && finishing[v] < finishing[u]) printf("%d -> %d: Forward\n", u, v);
        else printf("%d -> %d: Cross\n", u, v);
    }

    printf("\nDAG: %s\nTopological Order:", isDAG ? "Yes" : "No");
    if (isDAG) {
        while (!isStackEmpty()) printf(" %d", pop());
    } else {
        printf(" Not Possible");
    }
    printf("\n");

    return 0;
}
