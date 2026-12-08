#include <iostream>
#include "graph.h"

using namespace std;

void initDataKampus(Graph &G) {
    insertNode(G, "Gerbang");
    insertNode(G, "GKU");
    insertNode(G, "OpenLib");
    insertNode(G, "TULT");
    insertNode(G, "Kantin");
    insertNode(G, "Asrama");

    connectNode(G, "Gerbang", "GKU", 200);
    connectNode(G, "Gerbang", "OpenLib", 250);
    connectNode(G, "GKU", "OpenLib", 180);
    connectNode(G, "GKU", "TULT", 300);
    connectNode(G, "OpenLib", "Kantin", 150);
    connectNode(G, "TULT", "Kantin", 170);
    connectNode(G, "TULT", "Asrama", 240);
    connectNode(G, "Kantin", "Asrama", 190);
}

int main() {
    Graph G;
    createGraph(G);
    initDataKampus(G);

    int pilihan = -1;
    string loc1, loc2;
    int jarak;

    do {
        cout << "\n==============================================\n";
        cout << "   SISTEM NAVIGASI RUTE KAMPUS (ADT GRAPH)    \n";
        cout << "==============================================\n";
        cout << "1. Tampilkan Peta & Struktur Multi Linked List\n";
        cout << "2. Cari Rute Tercepat (Algoritma Dijkstra)\n";
        cout << "3. Penelusuran Lokasi Melebar (BFS)\n";
        cout << "4. Penelusuran Lokasi Mendalam (DFS)\n";
        cout << "5. Tambah Lokasi Baru (Insert Node)\n";
        cout << "6. Hubungkan / Ubah Jarak Jalur (Connect Edge)\n";
        cout << "7. Putus Jalur (Disconnect Edge)\n";
        cout << "8. Hapus Lokasi (Delete Node)\n";
        cout << "0. Keluar\n";
        cout << "----------------------------------------------\n";
        cout << "Pilih menu [0-8]: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Masukkan angka menu 0 sampai 8.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (pilihan) {
            case 1:
                printInfoGraph(G);
                break;
            case 2:
                cout << "Masukkan lokasi asal   (cth: Gerbang) : ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                cout << "Masukkan lokasi tujuan (cth: Asrama)  : ";
                cin >> loc2;
                cin.ignore(10000, '\n');
                findShortestPath(G, loc1, loc2);
                break;
            case 3:
                cout << "Masukkan lokasi awal BFS (cth: Gerbang): ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                printBFS(G, loc1);
                break;
            case 4:
                cout << "Masukkan lokasi awal DFS (cth: Gerbang): ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                printDFS(G, loc1);
                break;
            case 5:
                cout << "Masukkan nama lokasi baru (1 kata, tanpa spasi): ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                insertNode(G, loc1);
                cout << "[OK] Lokasi '" << loc1 << "' diproses.\n";
                break;
            case 6:
                cout << "Lokasi 1 (cth: gerbang)       : ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                cout << "Lokasi 2 (cth: asrama)        : ";
                cin >> loc2;
                cin.ignore(10000, '\n');
                cout << "Jarak dalam meter (cth: 1500) : ";
                if (!(cin >> jarak)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[!] Jarak harus angka saja (contoh: 1500), tanpa satuan 'meter'.\n";
                    break;
                }
                cin.ignore(10000, '\n');
                connectNode(G, loc1, loc2, jarak);
                break;
            case 7:
                cout << "Lokasi 1 : ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                cout << "Lokasi 2 : ";
                cin >> loc2;
                cin.ignore(10000, '\n');
                disconnectNode(G, loc1, loc2);
                break;
            case 8:
                cout << "Masukkan nama lokasi yang akan dihapus: ";
                cin >> loc1;
                cin.ignore(10000, '\n');
                deleteNode(G, loc1);
                break;
            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;
            default:
                cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
