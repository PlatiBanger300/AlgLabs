#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#define INF 1000000000
#define MAXN 100
#define MAXM 1000

typedef 
struct 
{
    int u;
    int v;
    int w;
} 
Lines;

//пинк флойд
void floydprint(int **next, int u, int v) {
    if (next[u][v] == -1) 
    {
        printf("(пути нет)\n");
        return;
    }
    int cur = u;
    printf("%d", cur);
    while (cur != v) 
    {
        cur = next[cur][v];
        printf(" -> %d", cur);
    }
    printf("\n");
}


void print_path_bellman(int *last, int s, int t) {
    if (last[t] == -2) 
    {
        printf("(пути нет)\n");
        return;
    }
    // инверсия пути
    int temp[MAXN];
    int len = 0;
    int cur = t;
    while (cur != -1) 
    {
        temp[len++] = cur;
        cur = last[cur];
    }

    if (temp[len-1] != s) 
    {
        printf("(пути нет)\n");
        return;
    }

    for (int i = len-1; i >= 0; --i) {
        printf("%d", temp[i]);
        if (i) printf(" -> ");
    }
    printf("\n");
}

int main() {
    int n = 9; //колво вершин
    Lines edges[] = {
        {1, 7, 1},
        {1, 9, 20},
        {2, 3, 5},
        {2, 5, 4},
        {2, 8, 3},
        {3, 7, 2},
        {4, 1, 6},
        {4, 9, 6},
        {5, 6, 9},
        {5, 7, 6},
        {6, 7, 2},
        {7, 8, 4},
        {8, 5, 4},
    };
    int m = sizeof(edges) / sizeof(edges[0]); //колво ребер
    int s = 2; //откуда 
    int t = 7; //куда

 
    printf("Выберите алгоритм:\n1 - Флойд-Уоршелл\n2 - Форда-Беллманн\n3 - Оба\nВыбор: ");
    int choice = 0;
    if (scanf("%d", &choice) != 1) {
        printf("Ошибка ввода выбора\n");
        return 1;
    }

    int *floydmatrix = (int*) malloc((n+1) * (n+1) * sizeof(int));
    if (!floydmatrix) 
    { 
        printf("Ошибка памяти\n"); 
        return 1; 
    }
   
    int **next = (int**) malloc((n+1) * sizeof(int*));
    if (!next) 
    { 
        free(floydmatrix); 
        printf("Ошибка памяти\n"); 
        return 1; 
    }
    for (int i = 0; i <= n; i++) 
    {
        next[i] = (int*) malloc((n+1) * sizeof(int));
        if (!next[i]) 
        { 
            printf("Ошибка памяти\n"); 
            return 1; 
        }
    }

    //заполнили нулями/инфинити
    for (int i = 1; i <= n; ++i) { //стр
        for (int j = 1; j <= n; ++j) { //стлб
            if (i == j) floydmatrix[i*(n+1) + j] = 0;
            else floydmatrix[i*(n+1) + j] = INF;
            next[i][j] = -1;
        }
    }

    // нормально заполняем
    for (int i = 0; i < m; ++i) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        if (u >= 1 && u <= n && v >=1 && v <= n) 
        {
            if (w < floydmatrix[u*(n+1) + v]) 
            {
                floydmatrix[u*(n+1) + v] = w;
                next[u][v] = v;
            }
        }
    }

    //флойд
    if (choice == 1 || choice == 3) 
    {
        for (int k = 1; k <= n; ++k) 
        {
            for (int i = 1; i <= n; ++i) 
            {
                int ik = floydmatrix[i*(n+1) + k];
                if (ik == INF) continue;
                for (int j = 1; j <= n; ++j) 
                {
                    int kj = floydmatrix[k*(n+1) + j];
                    if (kj == INF) continue;
                    int ij = floydmatrix[i*(n+1) + j];
                    if (ik + kj < ij) 
                    {
                        floydmatrix[i*(n+1) + j] = ik + kj;
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
        // Вывод результата для s -> t
        int st = floydmatrix[s*(n+1) + t];
        if (st >= INF) 
        {
            printf("Флойд: путь %d -> %d отсутствует (INF)\n", s, t);
        } 
        else 
        {
            printf("Флойд: расстояние %d -> %d = %d\n", s, t, st);
            printf("Флойд: путь: ");
            floydprint(next, s, t);
        }
    }

    //том форд
    if (choice == 2 || choice == 3) {
        
        int *d = (int*) malloc((n+1) * sizeof(int));
        int *last = (int*) malloc((n+1) * sizeof(int));
        if (!d || !last) 
        { 
            printf("Ошибка памяти для Форда\n"); 
            return 1; 
        }
        
        for (int i = 1; i <= n; i++) 
        { 
            d[i] = INF; 
            last[i] = -2; 
        }
        d[s] = 0;
        last[s] = -1;

        //заполняем минимальными расстоянияим массив d
        //в ласт кидаем вершины через которые дуем
        for (int f = 0; f < n-1; f++) 
        {
            int changed = 0;
            for (int i = 0; i < m; i++) 
            {
                int u = edges[i].u;
                int v = edges[i].v;
                int w = edges[i].w;
                if (u >=1 && u <= n && v >=1 && v <= n) 
                {
                    if (d[u] != INF && d[u] + w < d[v]) 
                    {
                        d[v] = d[u] + w;
                        last[v] = u;
                        changed = 1;
                    }
                }
            }
            if (!changed) break;
        }


        if (d[t] >= INF) 
        {
            printf("Форд: путь %d -> %d отсутствует (INF)\n", s, t);
        } 
        else 
        {
            printf("Форд: расстояние %d -> %d = %d\n", s, t, d[t]);
            printf("Форд: путь: ");
            print_path_bellman(last, s, t);
        }

        free(d);
        free(last);
    }

    free(floydmatrix);
    for (int i = 0; i <= n; ++i) free(next[i]);
    free(next);

    return 0;
}
