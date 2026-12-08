#include "graph.h"
#include <climits>
#include <cctype>

string toLowerStr(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
    return s;
}

void createGraph(Graph &G) {
    G.first = Nil;
}

adrNode allocateNode(infoGraph namaLokasi) {
    adrNode P = new ElmNode;
    P->info = namaLokasi;
    P->visited = false;
    P->firstEdge = Nil;
    P->next = Nil;
    return P;
}

adrEdge allocateEdge(adrNode tujuan, int jarak) {
    adrEdge E = new ElmEdge;
    E->node = tujuan;
    E->weight = jarak;
    E->next = Nil;
    return E;
}

adrNode findNode(Graph G, infoGraph namaLokasi) {
    adrNode P = G.first;
    string target = toLowerStr(namaLokasi);
    while (P != Nil) {
        if (toLowerStr(P->info) == target) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

adrEdge findEdge(adrNode asal, adrNode tujuan) {
    if (asal == Nil || tujuan == Nil) return Nil;
    adrEdge E = asal->firstEdge;
    while (E != Nil) {
        if (E->node == tujuan) {
            return E;
        }
        E = E->next;
    }
    return Nil;
}

void insertNode(Graph &G, infoGraph namaLokasi) {
    if (findNode(G, namaLokasi) != Nil) {
        cout << "[!] Lokasi '" << namaLokasi << "' sudah terdaftar.\n";
        return;
    }
    adrNode P = allocateNode(namaLokasi);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->next != Nil) {
            last = last->next;
        }
        last->next = P;
    }
}

void insertDirectedEdge(adrNode asal, adrNode tujuan, int jarak) {
    adrEdge existing = findEdge(asal, tujuan);
    if (existing != Nil) {
        existing->weight = jarak;
        return;
    }
    adrEdge E = allocateEdge(tujuan, jarak);
    if (asal->firstEdge == Nil) {
        asal->firstEdge = E;
    } else {
        adrEdge last = asal->firstEdge;
        while (last->next != Nil) {
            last = last->next;
        }
        last->next = E;
    }
}

void connectNode(Graph &G, infoGraph lokasi1, infoGraph lokasi2, int jarak) {
    adrNode N1 = findNode(G, lokasi1);
    adrNode N2 = findNode(G, lokasi2);

    if (N1 == Nil || N2 == Nil) {
        cout << "[!] Salah satu atau kedua lokasi tidak ditemukan.\n";
        return;
    }
    if (N1 == N2) {
        cout << "[!] Tidak dapat menghubungkan lokasi ke dirinya sendiri.\n";
        return;
    }
    if (jarak <= 0) {
        cout << "[!] Jarak harus lebih dari 0 meter.\n";
        return;
    }

    insertDirectedEdge(N1, N2, jarak);
    insertDirectedEdge(N2, N1, jarak);
    cout << "[OK] Jalur " << N1->info << " <-> " << N2->info << " diatur menjadi " << jarak << "m.\n";
}

void removeDirectedEdge(adrNode asal, adrNode tujuan) {
    if (asal == Nil || asal->firstEdge == Nil) return;

    adrEdge curr = asal->firstEdge;
    adrEdge prev = Nil;

    while (curr != Nil && curr->node != tujuan) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != Nil) {
        if (prev == Nil) {
            asal->firstEdge = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
    }
}

void disconnectNode(Graph &G, infoGraph lokasi1, infoGraph lokasi2) {
    adrNode N1 = findNode(G, lokasi1);
    adrNode N2 = findNode(G, lokasi2);

    if (N1 == Nil || N2 == Nil) {
        cout << "[!] Lokasi tidak ditemukan.\n";
        return;
    }
    if (findEdge(N1, N2) == Nil) {
        cout << "[!] Tidak ada jalur yang menghubungkan " << N1->info << " dan " << N2->info << ".\n";
        return;
    }

    removeDirectedEdge(N1, N2);
    removeDirectedEdge(N2, N1);
    cout << "[OK] Jalur antara " << N1->info << " dan " << N2->info << " berhasil diputus.\n";
}

void deleteNode(Graph &G, infoGraph namaLokasi) {
    adrNode target = findNode(G, namaLokasi);
    if (target == Nil) {
        cout << "[!] Lokasi '" << namaLokasi << "' tidak ditemukan.\n";
        return;
    }

    adrNode curr = G.first;
    while (curr != Nil) {
        if (curr != target) {
            removeDirectedEdge(curr, target);
        }
        curr = curr->next;
    }

    adrEdge E = target->firstEdge;
    while (E != Nil) {
        adrEdge tempE = E;
        E = E->next;
        delete tempE;
    }

    if (G.first == target) {
        G.first = target->next;
    } else {
        adrNode prev = G.first;
        while (prev->next != target) {
            prev = prev->next;
        }
        prev->next = target->next;
    }
    cout << "[OK] Lokasi '" << target->info << "' dan seluruh jalurnya berhasil dihapus.\n";
    delete target;
}

void resetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = false;
        P = P->next;
    }
}

void printInfoGraph(Graph G) {
    if (G.first == Nil) {
        cout << "Graph masih kosong.\n";
        return;
    }

    cout << "\n==============================================================\n";
    cout << "   REPRESENTASI MULTI LINKED LIST (PETA & KONEKSI KAMPUS)     \n";
    cout << "==============================================================\n";
    adrNode P = G.first;
    while (P != Nil) {
        cout << " [" << P->info << "]";
        adrEdge E = P->firstEdge;
        if (E == Nil) {
            cout << " -> (Belum ada jalur)";
        } else {
            while (E != Nil) {
                cout << " --(" << E->weight << "m)--> " << E->node->info;
                E = E->next;
            }
        }
        cout << "\n";
        P = P->next;
    }
    cout << "==============================================================\n";
}

void printBFS(Graph G, infoGraph startLokasi) {
    adrNode start = findNode(G, startLokasi);
    if (start == Nil) {
        cout << "[!] Lokasi awal tidak ditemukan.\n";
        return;
    }

    resetVisited(G);
    adrNode queueArr[100];
    int head = 0, tail = 0;

    start->visited = true;
    queueArr[tail++] = start;

    cout << "Hasil Traversal BFS dari [" << start->info << "]: ";
    while (head < tail) {
        adrNode curr = queueArr[head++];
        cout << curr->info;
        if (head < tail) cout << " -> ";

        adrEdge E = curr->firstEdge;
        while (E != Nil) {
            if (!E->node->visited) {
                E->node->visited = true;
                queueArr[tail++] = E->node;
            }
            E = E->next;
        }
    }
    cout << "\n";
}

void printDFS(Graph G, infoGraph startLokasi) {
    adrNode start = findNode(G, startLokasi);
    if (start == Nil) {
        cout << "[!] Lokasi awal tidak ditemukan.\n";
        return;
    }

    resetVisited(G);
    adrNode stackArr[500];
    int top = -1;

    stackArr[++top] = start;
    bool firstPrinted = true;

    cout << "Hasil Traversal DFS dari [" << start->info << "]: ";
    while (top >= 0) {
        adrNode curr = stackArr[top--];
        if (!curr->visited) {
            curr->visited = true;
            if (!firstPrinted) cout << " -> ";
            cout << curr->info;
            firstPrinted = false;

            adrEdge E = curr->firstEdge;
            while (E != Nil) {
                if (!E->node->visited) {
                    stackArr[++top] = E->node;
                }
                E = E->next;
            }
        }
    }
    cout << "\n";
}

void findShortestPath(Graph G, infoGraph startLokasi, infoGraph endLokasi) {
    adrNode start = findNode(G, startLokasi);
    adrNode finish = findNode(G, endLokasi);

    if (start == Nil || finish == Nil) {
        cout << "[!] Lokasi asal atau tujuan tidak ditemukan.\n";
        return;
    }

    adrNode nodes[100];
    int dist[100];
    int prevIdx[100];
    bool processed[100];
    int n = 0;
    int startIdx = -1, endIdx = -1;

    adrNode P = G.first;
    while (P != Nil && n < 100) {
        nodes[n] = P;
        dist[n] = INT_MAX;
        prevIdx[n] = -1;
        processed[n] = false;
        if (P == start) startIdx = n;
        if (P == finish) endIdx = n;
        n++;
        P = P->next;
    }

    dist[startIdx] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int minDist = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processed[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == endIdx) break;
        processed[u] = true;

        adrEdge E = nodes[u]->firstEdge;
        while (E != Nil) {
            int v = -1;
            for (int i = 0; i < n; i++) {
                if (nodes[i] == E->node) {
                    v = i;
                    break;
                }
            }
            if (v != -1 && !processed[v] && dist[u] != INT_MAX) {
                if (dist[u] + E->weight < dist[v]) {
                    dist[v] = dist[u] + E->weight;
                    prevIdx[v] = u;
                }
            }
            E = E->next;
        }
    }

    if (dist[endIdx] == INT_MAX) {
        cout << "[!] Tidak ada jalur yang menghubungkan " << start->info << " ke " << finish->info << ".\n";
        return;
    }

    int path[100];
    int pathLen = 0;
    for (int curr = endIdx; curr != -1; curr = prevIdx[curr]) {
        path[pathLen++] = curr;
    }

    cout << "\n--- HASIL PENCARIAN RUTE TERCEPAT (DIJKSTRA) ---\n";
    cout << "Rute Optimal : ";
    for (int i = pathLen - 1; i >= 0; i--) {
        cout << nodes[path[i]]->info;
        if (i > 0) cout << " -> ";
    }
    cout << "\nTotal Jarak  : " << dist[endIdx] << " meter\n";
    cout << "------------------------------------------------\n";
}
