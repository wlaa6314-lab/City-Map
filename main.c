#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 100
#define NAME_LEN   50
#define INF        1000000000

/* ---------- Adjacency list node ---------- */
typedef struct Edge {
    int to;
    int weight;
    struct Edge *next;
} Edge;

/* ---------- Graph ---------- */
typedef struct {
    char names[MAX_CITIES][NAME_LEN];
    Edge *adj[MAX_CITIES];
    int count;
} Graph;

/* Return index of city, or -1 if not found */
int findCity(Graph *g, const char *name)
{
    int i;
    for (i = 0; i < g->count; i++) {
        if (strcmp(g->names[i], name) == 0)
            return i;
    }
    return -1;
}

/* Return index of city, adding it if it does not exist */
int getCityIndex(Graph *g, const char *name)
{
    int idx = findCity(g, name);
    if (idx != -1)
        return idx;
    if (g->count >= MAX_CITIES) {
        printf("Error: too many cities.\n");
        exit(1);
    }
    strcpy(g->names[g->count], name);
    g->adj[g->count] = NULL;
    g->count++;
    return g->count - 1;
}

/* Add directed edge u -> v */
void addEdge(Graph *g, int u, int v, int w)
{
    Edge *e = (Edge *)malloc(sizeof(Edge));
    if (e == NULL) {
        printf("Error: out of memory.\n");
        exit(1);
    }
    e->to = v;
    e->weight = w;
    e->next = g->adj[u];
    g->adj[u] = e;
}

/* Build graph from file: City1 City2 distance (roads are two-way) */
int loadGraph(Graph *g, const char *filename)
{
    FILE *fp;
    char c1[NAME_LEN], c2[NAME_LEN];
    int d, u, v;

    g->count = 0;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open file '%s'\n", filename);
        return 0;
    }
    while (fscanf(fp, "%49s %49s %d", c1, c2, &d) == 3) {
        u = getCityIndex(g, c1);
        v = getCityIndex(g, c2);
        addEdge(g, u, v, d);
        addEdge(g, v, u, d);
    }
    fclose(fp);
    return 1;
}

void printGraph(Graph *g)
{
    int i;
    Edge *e;
    printf("\n--- Adjacency List ---\n");
    for (i = 0; i < g->count; i++) {
        printf("%s:", g->names[i]);
        e = g->adj[i];
        while (e != NULL) {
            printf(" -> %s(%d)", g->names[e->to], e->weight);
            e = e->next;
        }
        printf("\n");
    }
}

/* ---------- Dijkstra ---------- */
void dijkstra(Graph *g, int src, int dist[], int parent[])
{
    int visited[MAX_CITIES];
    int i, step, u, min;
    Edge *e;

    for (i = 0; i < g->count; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = 0;
    }
    dist[src] = 0;

    for (step = 0; step < g->count; step++) {
        u = -1;
        min = INF;
        for (i = 0; i < g->count; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }
        if (u == -1)
            break;
        visited[u] = 1;

        e = g->adj[u];
        while (e != NULL) {
            if (!visited[e->to] && dist[u] + e->weight < dist[e->to]) {
                dist[e->to] = dist[u] + e->weight;
                parent[e->to] = u;
            }
            e = e->next;
        }
    }
}

/* Print shortest route from src to dest */
void printRoute(Graph *g, int src, int dest, int dist[], int parent[])
{
    int path[MAX_CITIES];
    int len = 0;
    int cur, i;

    if (dist[dest] == INF) {
        printf("No route between %s and %s.\n", g->names[src], g->names[dest]);
        return;
    }

    cur = dest;
    while (cur != -1) {
        path[len++] = cur;
        cur = parent[cur];
    }

    printf("\nShortest route: ");
    for (i = len - 1; i >= 0; i--) {
        printf("%s", g->names[path[i]]);
        if (i > 0)
            printf(" -> ");
    }
    printf("\nTotal distance: %d\n", dist[dest]);
}

void freeGraph(Graph *g)
{
    int i;
    Edge *e, *tmp;
    for (i = 0; i < g->count; i++) {
        e = g->adj[i];
        while (e != NULL) {
            tmp = e;
            e = e->next;
            free(tmp);
        }
        g->adj[i] = NULL;
    }
}

int main(void)
{
    Graph g;
    char filename[100], from[NAME_LEN], to[NAME_LEN];
    int dist[MAX_CITIES], parent[MAX_CITIES];
    int src, dest;

    printf("Enter file name (e.g. cities.txt): ");
    scanf("%99s", filename);

    if (!loadGraph(&g, filename))
        return 1;

    printGraph(&g);

    printf("\nEnter source city: ");
    scanf("%49s", from);
    printf("Enter destination city: ");
    scanf("%49s", to);

    src = findCity(&g, from);
    dest = findCity(&g, to);
    if (src == -1 || dest == -1) {
        printf("Error: city not found.\n");
        freeGraph(&g);
        return 1;
    }

    dijkstra(&g, src, dist, parent);
    printRoute(&g, src, dest, dist, parent);

    freeGraph(&g);
    return 0;
}
