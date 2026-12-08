# Sistem Navigasi Rute Kampus (ADT Graph)
Mohammad Ersa Ramadhan (103012400013)
Nazhmi Rio Rabbani (103012400275)
Muhammad Rasya Hamdani (103012400025)

Implementasi struktur data **Weighted Undirected Graph** berbasis **Multi Linked List** dalam bahasa C++ untuk mensimulasikan pemetaan gedung, penelusuran lokasi, serta pencarian rute tercepat di lingkungan kampus.

**Pengembang:** Mohammad Ersa Ramadhan, Nazhmi Rio Rabbani, Muhammad Rasya Hamdani — S1 Informatika, Telkom University

---

## Konsep Struktur Data & Algoritma

Program ini disusun menggunakan pendekatan **Abstract Data Type (ADT)** dengan pemisahan file header, implementasi primitif, dan program utama:

* **Representasi Multi Linked List (Adjacency List):**
  * `ElmNode` (*Parent List*): Menyimpan data simpul lokasi/gedung (`info`), status kunjungan (`visited`), pointer ke daftar jalur (`firstEdge`), dan pointer ke simpul berikutnya (`next`).
  * `ElmEdge` (*Child List*): Menyimpan sisi penghubung antar-lokasi secara dua arah (*undirected*), pointer ke simpul tujuan (`node`), bobot jarak dalam satuan meter (`weight`), dan pointer ke jalur berikutnya (`next`).
* **Traversal Graph:**
  * **Breadth-First Search (BFS):** Menelusuri simpul secara melebar per tingkat menggunakan struktur antrean (*Queue*).
  * **Depth-First Search (DFS):** Menelusuri simpul secara mendalam hingga cabang terjauh menggunakan struktur tumpukan (*Stack*).
* **Pencarian Rute Tercepat (Algoritma Dijkstra):**
  * Menghitung akumulasi bobot jarak minimum dari lokasi asal ke lokasi tujuan dan merekonstruksi rute paling efisien, termasuk menyesuaikan rute secara otomatis apabila terdapat jalur yang diputus atau diubah jaraknya.

---

## Struktur File Proyek

| Nama File | Fungsi |
| :--- | :--- |
| `graph.h` | File header berisi definisi tipe pointer (`adrNode`, `adrEdge`), struktur `ElmNode`, `ElmEdge`, `Graph`, serta prototipe fungsi/prosedur. |
| `graph.cpp` | File implementasi seluruh operasi primitif graf (`insertNode`, `connectNode`, `disconnectNode`, `deleteNode`), traversal (`printBFS`, `printDFS`), dan algoritma Dijkstra (`findShortestPath`). |
| `main.cpp` | Program utama berisi inisialisasi peta awal kampus (`Gerbang`, `GKU`, `OpenLib`, `TULT`, `Kantin`, `Asrama`) dan antarmuka menu interaktif berbasis konsol. |
| `NavigasiGraph.cbp` | File konfigurasi project untuk IDE Code::Blocks. |

---

## Fitur Menu Program

1. **Tampilkan Peta & Struktur Multi Linked List:** Menampilkan seluruh simpul gedung beserta daftar koneksi dan bobot jaraknya.
2. **Cari Rute Tercepat (Dijkstra):** Mencari jalur dengan total jarak terpendek antara dua lokasi.
3. **Penelusuran Melebar (BFS):** Menampilkan urutan kunjungan simpul berdasarkan kedekatan level dari titik awal.
4. **Penelusuran Mendalam (DFS):** Menampilkan urutan kunjungan simpul secara mendalam dari titik awal.
5. **Tambah Lokasi Baru (`Insert Node`):** Menambahkan simpul gedung/lokasi baru ke dalam graf.
6. **Hubungkan / Ubah Jarak Jalur (`Connect Edge`):** Membuat jalur dua arah baru atau memperbarui bobot jarak antar-lokasi.
7. **Putus Jalur (`Disconnect Edge`):** Menghapus sisi penghubung antara dua lokasi dan membebaskan alokasi memorinya.
8. **Hapus Lokasi (`Delete Node`):** Menghapus simpul lokasi beserta seluruh jalur yang terhubung dengannya.

---

## Cara Menjalankan Program

### Menggunakan Code::Blocks (Windows)
1. Pastikan seluruh file (`main.cpp`, `graph.h`, `graph.cpp`, dan `NavigasiGraph.cbp`) berada dalam satu folder yang sama.
2. Buka file `NavigasiGraph.cbp` melalui **Code::Blocks**.
3. Tekan **`F9`** (**Build and Run**) untuk melakukan kompilasi dan menjalankan program.

### Menggunakan Terminal (`g++`)
```bash
g++ main.cpp graph.cpp -o NavigasiGraph
./NavigasiGraph
