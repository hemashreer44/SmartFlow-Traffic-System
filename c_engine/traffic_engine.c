#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>

#define N 8
#define E 21
#define INF DBL_MAX
#define MAX_HEAP 256

typedef struct
{
    int to;
    double distance;
    int congestion;
} Edge;

typedef struct
{
    char name[40];
    double lat, lon;
} Node;

typedef struct
{
    int vertex;
    double distance;
} HeapNode;

typedef struct
{
    HeapNode data[MAX_HEAP];
    int size;
} MinHeap;

/* Bengaluru Locations */

Node nodes[N] =
{
    {"Silk Board",12.9177,77.6233},
    {"BTM Layout",12.9166,77.6101},
    {"Madiwala",12.9216,77.6174},
    {"HSR Layout",12.9116,77.6389},
    {"Koramangala",12.9352,77.6245},
    {"Electronic City",12.8452,77.6602},
    {"Bommanahalli",12.8996,77.6170},
    {"JP Nagar",12.9063,77.5857}
};

/* Graph Representation */

Edge edges[E] =
{
    {1,2.0,2},{2,1.5,3},{3,3.0,1},
    {4,3.8,2},{6,3.2,2},

    {0,2.0,2},{2,1.8,1},{7,4.2,1},

    {0,1.5,3},{1,1.8,1},{4,2.5,2},

    {0,3.0,1},{4,3.5,1},{5,8.0,2},

    {0,3.8,2},{2,2.5,2},{3,3.5,1},

    {3,8.0,2},{6,4.0,2},

    {0,3.2,2},{5,6.0,2}
};

/* Adjacency List Offsets */

int offsets[N+1] =
{
    0,5,8,11,14,17,19,21,21
};

/* Binary Min Heap Functions */

void swap(HeapNode *a, HeapNode *b)
{
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void heap_init(MinHeap *heap)
{
    heap->size = 0;
}

void heap_push(MinHeap *heap, int vertex, double distance)
{
    if(heap->size >= MAX_HEAP)
        return;

    int i = heap->size++;

    heap->data[i].vertex = vertex;
    heap->data[i].distance = distance;

    while(i > 0)
    {
        int parent = (i - 1) / 2;

        if(heap->data[parent].distance <=
           heap->data[i].distance)
            break;

        swap(&heap->data[parent], &heap->data[i]);

        i = parent;
    }
}

HeapNode heap_pop(MinHeap *heap)
{
    HeapNode result = heap->data[0];

    heap->data[0] = heap->data[--heap->size];

    int i = 0;

    while(1)
    {
        int left = 2*i + 1;
        int right = 2*i + 2;
        int smallest = i;

        if(left < heap->size &&
           heap->data[left].distance <
           heap->data[smallest].distance)
        {
            smallest = left;
        }

        if(right < heap->size &&
           heap->data[right].distance <
           heap->data[smallest].distance)
        {
            smallest = right;
        }

        if(smallest == i)
            break;

        swap(&heap->data[i], &heap->data[smallest]);

        i = smallest;
    }

    return result;
}

/* Traffic Weight Calculation */

double calculate_cost(double distance, int congestion)
{
    double factor = 1.0 + congestion * 0.65;

    return distance * factor;
}

/* Dijkstra's Algorithm Using Min Heap */

void dijkstra(int source, double dist[],
              int prev[], int updated[])
{
    MinHeap heap;

    heap_init(&heap);

    for(int i = 0; i < N; i++)
    {
        dist[i] = INF;
        prev[i] = -1;
    }

    dist[source] = 0;

    heap_push(&heap, source, 0);

    while(heap.size > 0)
    {
        HeapNode current = heap_pop(&heap);

        int u = current.vertex;

        if(current.distance > dist[u])
            continue;

        for(int j = offsets[u]; j < offsets[u+1]; j++)
        {
            Edge e = edges[j];

            double cost =
                calculate_cost(e.distance, updated[j]);

            double new_distance = dist[u] + cost;

            if(new_distance < dist[e.to])
            {
                dist[e.to] = new_distance;

                prev[e.to] = u;

                heap_push(&heap, e.to, new_distance);
            }
        }
    }
}

/* Main Function */

int main(int argc, char **argv)
{
    int source = 0;
    int target = 5;

    int updated[E];

    for(int i = 0; i < E; i++)
        updated[i] = edges[i].congestion;

    if(argc >= 3)
    {
        source = atoi(argv[1]);
        target = atoi(argv[2]);
    }

    if(argc >= E + 3)
    {
        for(int i = 0; i < E; i++)
        {
            int value = atoi(argv[i+3]);

            if(value >= 0 && value <= 3)
                updated[i] = value;
        }
    }

    if(source < 0 || source >= N ||
       target < 0 || target >= N)
    {
        puts("{\"error\":\"Invalid location\"}");
        return 1;
    }

    double dist[N];

    int prev[N];

    dijkstra(source, dist, prev, updated);

    if(dist[target] == INF)
    {
        puts("{\"error\":\"No route found\"}");
        return 0;
    }

    /* Reconstruct Path */

    int path[N];

    int count = 0;

    int cur = target;

    while(cur != -1 && count < N)
    {
        path[count++] = cur;

        cur = prev[cur];
    }

    if(count == 0 || path[count-1] != source)
    {
        puts("{\"error\":\"Path reconstruction failed\"}");
        return 1;
    }

    /* Calculate Distance and Congestion */

    double km = 0;

    int high = 0;

    for(int i = 0; i < count-1; i++)
    {
        int a = path[i];
        int b = path[i+1];

        for(int j = offsets[a]; j < offsets[a+1]; j++)
        {
            if(edges[j].to == b)
            {
                km += edges[j].distance;

                if(updated[j] >= 2)
                    high++;

                break;
            }
        }
    }

    /* JSON Output */

    printf(
        "{\"source\":\"%s\","
        "\"destination\":\"%s\","
        "\"cost\":%.2f,"
        "\"distance\":%.1f,"
        "\"path\":[",
        nodes[source].name,
        nodes[target].name,
        dist[target],
        km
    );

    for(int i = count-1; i >= 0; i--)
    {
        int id = path[i];

        printf(
            "%s{\"id\":%d,\"name\":\"%s\","
            "\"lat\":%.4f,\"lon\":%.4f}",
            i == count-1 ? "" : ",",
            id,
            nodes[id].name,
            nodes[id].lat,
            nodes[id].lon
        );
    }

    printf(
        "],\"high_traffic_segments\":%d}",
        high
    );

    return 0;
}