#include <iostream>
#include <vector>
#include <limits>

using namespace std;

struct Edge{
    int u,v; //u起点，v终点
    int w; //边权
};

// s--2-->a--1-->b--3-->c
//        |      |
//        |-(-2)-| 

Edge e1 = {.u = 0, .v = 1, .w = 2};
Edge e2 = {.u = 1, .v = 2, .w = 1};
Edge e3 = {.u = 3, .v = 2, .w = -4};
Edge e4 = {.u = 2, .v = 3, .w = 3};
vector<Edge> edges = {e1, e3, e2, e4}; 

int v = edges.size(); //顶点数
constexpr int INF = std::numeric_limits<int>::max();
vector<int> dist(v, INF); //类的构造函数vector 的 (size, value) 构造函数；初始化距离为无穷大
//没有对边进行拓扑排序，就是按照边的顺序进行松弛操作

int main(){
    dist[0] = 0; //源点距离为0
    //初始化
    for(int i = 0; i < v; i++){
        for(const auto& edge :edges){
            if(dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.w){
                dist[edge.v] = dist[edge.u] + edge.w;
            }
        }
    }
    //检测所有负权环波及的顶点
    for(int i = 0; i < v; i++){
        for(const auto& edge :edges){
            if(dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.w){
                dist[edge.v] = -INF;
            }
        }
    }
    printf("dist: ");
    for(int i = 0; i < v; i++){
        if(dist[i] == INF){
            printf("INF ");
        }else{
            printf("%d ", dist[i]);
        }
    }
    printf("\n");
}





