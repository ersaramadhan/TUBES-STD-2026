#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED


#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

typedef string infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

// Representasi Sisi / Jalur (Child List pada Multi Linked List)
struct ElmEdge {
    adrNode node;       // Menunjuk ke lokasi tujuan
    int weight;         // Bobot jarak (dalam meter)
    adrEdge next;       // Pointer ke jalur berikutnya dari node yang sama
};

// Representasi Simpul / Lokasi (Parent List pada Multi Linked List)
struct ElmNode {
    infoGraph info;     // Nama gedung/lokasi
    bool visited;       // Penanda kunjungan untuk BFS & DFS
    adrEdge firstEdge;  // Pointer ke daftar jalur terhubung
    adrNode next;       // Pointer ke simpul lokasi berikutnya
};

// Struktur Utama Graph
struct Graph {
    adrNode first;
};

// Primitif Pembuatan & Alokasi Memori
void createGraph(Graph &G);
adrNode allocateNode(infoGraph namaLokasi);
adrEdge allocateEdge(adrNode tujuan, int jarak);

// Primitif Pencarian
adrNode findNode(Graph G, infoGraph namaLokasi);
adrEdge findEdge(adrNode asal, adrNode tujuan);

// Primitif Operasi Graph (Insert, Connect, Disconnect, Delete)
void insertNode(Graph &G, infoGraph namaLokasi);
void connectNode(Graph &G, infoGraph lokasi1, infoGraph lokasi2, int jarak);
void disconnectNode(Graph &G, infoGraph lokasi1, infoGraph lokasi2);
void deleteNode(Graph &G, infoGraph namaLokasi);

// Primitif Penelusuran & Algoritma Rute Tercepat
void resetVisited(Graph &G);
void printInfoGraph(Graph G);
void printBFS(Graph G, infoGraph startLokasi);
void printDFS(Graph G, infoGraph startLokasi);
void findShortestPath(Graph G, infoGraph startLokasi, infoGraph endLokasi);

#endif // GRAPH_H_INCLUDED
