#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

// 邻接表：adj[u] = {(v1, w1), (v2, w2), ...}  表示有向边 u → v
vector<vector<pair<int, int>>> adj;

constexpr int INF = numeric_limits<int>::max();

void addEdge(int u, int v, int w) {
    adj[u].push_back({v, w});   // 有向边 u → v
}

void dijkstra(int src) {
    int n = adj.size();

    // 1. 初始化 dist 数组，src 的 dist 设为 0，其余为 INF
    //src（source）是你指定的起点，不是由图的入度推断出来的。你调 dijkstra(0) 就是从顶点 0 开始算最短路径，调 dijkstra(2) 就是从顶点 2 开始
    vector<int> dist(n, INF);
    dist[src] = 0;
    // 2. 用优先队列（最小堆）存储 (dist, 顶点)
    //    Hint: priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    //    pq.push({0, src});
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;//先比较 first，如果 first 不同就出结果 如果 first 相等，再比较 second，所以：
    //pq里的<int,int>对，first = 距离, second = 节点编号 → 堆按距离排序
    pq.push({0,0}); 

    // 3. 主循环：当队列非空时...
    //    a. 取出堆顶 (u, d)
    //    b. 如果 d > dist[u]，说明这个条目过时了，跳过（惰性删除）
    //    c. 遍历 u 的每一条出边 (v, w)，尝试松弛：
    //       if (dist[v] > dist[u] + w) 就更新并推入队列
    while (!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();//pop后堆会重建吗
        
        if(d > dist[u]) continue; // 如果 d > dist[u]，说明这个条目过时了，跳过（惰性删除）
        //但为什么 Dijkstra 用堆而不用队列？
        //问题出在有向图规模大了以后。来看一个反例：
        //      0 ──10──→ 1 --> ……
        //       \        /
        //       1→ 2 →1→
        //这个反例里，1 的非最长路径10可能会被优先用到。 是一种浪费，用priority_queue可以保证每次取出的都是当前最短的路径，避免了这种浪费。
        for (auto [v,w] : adj[u]){
            if (dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    // 4. 打印结果
    printf("the shortest path of src: %d \n", src);
    for (int i = 0; i < n; ++i) {
        if (dist[i] == INF) {
            printf("-> %d : INF\n", i);
        } else {
            printf("-> %d : %d\n", i, dist[i]); 
        }
    }
}

int main(){
    //         4           5           3
    //   (0) ─────→ (1) ─────→ (3) ─────→ (5)
    //    │          │                   ↗
    //    │          │                2
    //   2│         1│              /
    //    ↓          ↓             /
    //   (2) ──6──→ (4) ──────────
    //
    //  有向边（u -> v (weight)）:
    //    0 -> 1 (4)    0 -> 2 (2)    1 -> 3 (5)
    //    1 -> 4 (1)    2 -> 4 (6)    3 -> 5 (3)
    //    4 -> 5 (2)
    //
    //  预期结果（源点为 0）:
    //    -> 0 : 0    -> 1 : 4    -> 2 : 2
    //    -> 3 : 9    -> 4 : 5    -> 5 : 7

    int n = 6;
    adj.resize(n);

    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(1, 3, 5);
    addEdge(1, 4, 1);
    addEdge(2, 4, 6);
    addEdge(3, 5, 3);
    addEdge(4, 5, 2);

    dijkstra(0);

    return 0;
}
