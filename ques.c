#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Node {
    int v, w;
    struct Node* next;
} Node;

typedef struct {
    int V;
    Node** adj;
} Graph;

Graph* createGraph(int V) {
    Graph* g = malloc(sizeof(Graph));
    g->V = V;
    g->adj = calloc(V, sizeof(Node*));
    return g;
}

void addEdge(Graph* g, int u, int v, int w) {
    Node* n = malloc(sizeof(Node));
    n->v = v;  
    n->w = w;
    n->next = g->adj[u];
    g->adj[u] = n;

  
    Node* m = malloc(sizeof(Node));
    m->v = u;
    m->w = w;
    m->next = g->adj[v];
    g->adj[v] = m;
}

void BFS(Graph* g, int start) {
    int visited[g->V];
    for(int i=0;i<g->V;i++) visited[i]=0;

    int queue[g->V], front=0, rear=0;
    visited[start] = 1;
    queue[rear++] = start;

    while(front < rear) {
        int u = queue[front++];
        printf("%d ", u);

        for(Node* t = g->adj[u]; t; t=t->next){
            if(!visited[t->v]){
                visited[t->v] = 1;
                queue[rear++] = t->v;
            }
        }
    }
}

void DFSUtil(Graph* g, int u, int visited[]) {
    visited[u] = 1;
    printf("%d ", u);

    for(Node* t=g->adj[u]; t; t=t->next)
        if(!visited[t->v])
            DFSUtil(g, t->v, visited);
}

void DFS(Graph* g, int start) {
    int visited[g->V];
    for(int i=0;i<g->V;i++) visited[i]=0;
    DFSUtil(g, start, visited);
}


int minKey(int key[], int mstSet[], int V) {
    int min = INT_MAX, idx = -1;
    for(int i=0;i<V;i++)
        if(!mstSet[i] && key[i] < min)
            min = key[i], idx = i;
    return idx;
}

void Prim(Graph* g) {
    int V=g->V;
    int key[V], parent[V], mstSet[V];
    for(int i=0;i<V;i++) key[i]=INT_MAX, mstSet[i]=0;

    key[0]=0;  
    parent[0]=-1;

    for(int c=0;c<V-1;c++){
        int u = minKey(key, mstSet, V);
        mstSet[u] = 1;

        for(Node* t=g->adj[u]; t; t=t->next) {
            int v=t->v;
            if(!mstSet[v] && t->w < key[v])
                parent[v]=u, key[v]=t->w;
        }
    }

    printf("\nPrim MST:\n");
    for(int i=1;i<V;i++)
        printf("%d - %d (w=%d)\n", parent[i], i, key[i]);
}


typedef struct {
    int u, v, w;
} Edge;

int find(int parent[], int i){
    if(parent[i]==i) return i;
    return parent[i] = find(parent, parent[i]);
}

void Union(int parent[], int rank[], int x, int y){
    if(rank[x] < rank[y]) parent[x]=y;
    else if(rank[x] > rank[y]) parent[y]=x;
    else parent[y]=x, rank[x]++;
}

int cmp(const void* a, const void* b){
    return ((Edge*)a)->w - ((Edge*)b)->w;
}

void Kruskal(Graph* g){
    Edge edges[g->V * g->V];
    int E=0;

    for(int u=0;u<g->V;u++)
        for(Node* t=g->adj[u]; t; t=t->next)
            if(u < t->v) edges[E++] = (Edge){u, t->v, t->w};

    qsort(edges, E, sizeof(Edge), cmp);

    int parent[g->V], rank[g->V];
    for(int i=0;i<g->V;i++) parent[i]=i, rank[i]=0;

    printf("\nKruskal MST:\n");
    for(int i=0,cnt=0; cnt < g->V-1 && i<E; i++){
        int x = find(parent, edges[i].u);
        int y = find(parent, edges[i].v);
        if(x != y){
            printf("%d - %d (w=%d)\n", edges[i].u, edges[i].v, edges[i].w);
            Union(parent, rank, x, y);
            cnt++;
        }
    }
}


int minDist(int dist[], int vis[], int V){
    int m = INT_MAX, idx=-1;
    for(int i=0;i<V;i++)
        if(!vis[i] && dist[i] < m)
            m=dist[i], idx=i;
    return idx;
}

void Dijkstra(Graph* g, int src){
    int V=g->V;
    int dist[V], vis[V];
    for(int i=0;i<V;i++) dist[i]=INT_MAX, vis[i]=0;

    dist[src]=0;

    for(int c=0;c<V-1;c++){
        int u=minDist(dist, vis, V);
        vis[u]=1;

        for(Node* t=g->adj[u]; t; t=t->next){
            int v = t->v;
            if(!vis[v] && dist[u]!=INT_MAX && dist[u]+t->w < dist[v])
                dist[v] = dist[u] + t->w;
        }
    }

    printf("\nDijkstra distances:\n");
    for(int i=0;i<V;i++)
        printf("0 -> %d = %d\n", i, dist[i]);
}

int main(){
    int V = 5;
    Graph* g = createGraph(V);

    addEdge(g,0,1,2);
    addEdge(g,0,3,6);
    addEdge(g,1,2,3);
    addEdge(g,1,3,8);
    addEdge(g,1,4,5);
    addEdge(g,2,4,7);
    addEdge(g,3,4,9);

    printf("BFS: ");
    BFS(g,0);

    printf("\nDFS: ");
    DFS(g,0);

    Prim(g);
    Kruskal(g);
    Dijkstra(g,0);

    return 0;
}
