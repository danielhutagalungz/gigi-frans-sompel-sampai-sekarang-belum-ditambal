#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cctype>
using namespace std;

#define MAX 20

const int TABLE_SIZE = 11;
const int JUMLAH_KOTA = 10;
const int TARIF = 4000;

struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};

struct Transaksi {
    int id;
    Paket muatan[MAX];
    int jumlah;
    int tujuan;
    int jarak;
    int biayaPaket;
    int ongkir;
    int total;
};

struct Edge {
    int src, dest, weight;
};

// ubah angka menjadi format rupiah, contoh 45000 -> Rp 45.000
string formatRupiah(int nilai) {
    string hasil = "";
    int hitung = 0;

    if (nilai == 0) {
        return "Rp 0";
    }

    // ambil digit satu per satu dari belakang
    while (nilai > 0) {
        hasil = char('0' + nilai % 10) + hasil;
        nilai = nilai / 10;
        hitung++;

        // titik pemisah ribuan
        if (hitung % 3 == 0 && nilai > 0) {
            hasil = "." + hasil;
        }
    }

    return "Rp " + hasil;
}

string keHurufKecil(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        teks[i] = tolower(teks[i]);
    }
    return teks;
}

int inputAngka(string pesan) {
    int angka;

    cout << pesan;
    while (!(cin >> angka)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus berupa angka !" << endl;
        cout << pesan;
    }
    cin.ignore(1000, '\n');

    return angka;
}

void cetakHeader() {
    cout << "ID    Nama Barang                  Kategori    Biaya Dasar" << endl;
    cout << "------------------------------------------------------------" << endl;
}

void cetakPaket(Paket p) {
    string nama = p.nama;
    string kategori = p.kategori;

    // rapikan kolom agar sejajar
    while (nama.length() < 29) {
        nama += " ";
    }
    while (kategori.length() < 12) {
        kategori += " ";
    }

    cout << p.id << "   " << nama << kategori << formatRupiah(p.biaya) << endl;
}

// =====================================================================
// FITUR 2 (WAJIB) : Pencarian Paket Berdasarkan ID / Nomor Resi
// Materi : Hash
// - seluruh data paket disimpan menggunakan Hash Table dengan key = ID Paket
// - pengguna dapat mencari detail paket dengan cepat hanya dengan memasukkan
//   ID Paket
// metode hash : chaining (key % TABLE_SIZE)
// =====================================================================

class HashTable {
private:
    vector<list<Paket>> table;

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    HashTable() {
        table.resize(TABLE_SIZE);
    }

    void insert(Paket p) {
        int index = hashFunction(p.id);

        table[index].push_back(p);
    }

    bool search(int key, Paket &hasil, int &bucket) {
        bucket = hashFunction(key);

        for (Paket p : table[bucket]) {
            if (p.id == key) {
                hasil = p;
                return true;
            }
        }

        return false;
    }
};

// =====================================================================
// FITUR 4 (WAJIB, bagian Hash) : Manajemen Daftar Pengiriman & Riwayat Transaksi
// Materi : Array & Hash
// transaksi pengiriman disimpan di hash table dengan key = ID Transaksi,
// sehingga detail riwayat dapat dicari berdasarkan ID Transaksi
// =====================================================================
class HashTransaksi {
private:
    vector<list<Transaksi>> table;

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    HashTransaksi() {
        table.resize(TABLE_SIZE);
    }

    void insert(Transaksi t) {
        int index = hashFunction(t.id);

        table[index].push_back(t);
    }

    bool search(int key, Transaksi &hasil) {
        int index = hashFunction(key);

        for (Transaksi t : table[index]) {
            if (t.id == key) {
                hasil = t;
                return true;
            }
        }

        return false;
    }
};

// =====================================================================
// GRAPH : jaringan cabang / kota (titik 0 sampai 9), dipakai oleh
// FITUR 5 (BFS & DFS), FITUR 6 (Dijkstra), dan FITUR 7 (Kruskal / MST)
// =====================================================================

class Graph {
private:
    int V;
    vector<vector<int>> adjMatrix;
    vector<Edge> edges;

    void dfsUntil(int currentVertex, vector<bool>& visited) {
        visited[currentVertex] = true;
        cout << currentVertex;

        for (int i = 0; i < V; i++) {
            if (adjMatrix[currentVertex][i] != 0 && !visited[i]) {
                cout << " -> ";
                dfsUntil(i, visited);
            }
        }
    }

public:
    Graph(int jumlahVertex) {
        V = jumlahVertex;
        adjMatrix.resize(V, vector<int>(V, 0));
    }

    void addEdge(int u, int v, int weight) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight;
        edges.push_back({u, v, weight});
    }

    // ---------- FITUR 5 (WAJIB) : Simulasi Penelusuran Jaringan Cabang ----------
    // Materi : Traversal Graf (BFS & DFS)
    // menampilkan urutan kunjungan ke seluruh cabang / kota yang terhubung
    // mulai dari Gudang Pusat (titik 0)
    // BFS : penelusuran berdasarkan jangkauan terdekat (pakai queue)
    void bfs(int startVertex) {
        vector<bool> visited(V, false);
        queue<int> titikVisit;

        visited[startVertex] = true;
        titikVisit.push(startVertex);

        bool pertama = true;

        while (!titikVisit.empty()) {
            int currentVertex = titikVisit.front();
            titikVisit.pop();

            if (!pertama) {
                cout << " -> ";
            }
            cout << currentVertex;
            pertama = false;

            for (int i = 0; i < V; i++) {
                if (adjMatrix[currentVertex][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    titikVisit.push(i);
                }
            }
        }
        cout << endl;
    }

    // ---------- FITUR 5 (lanjutan) : Traversal Graf (DFS) ----------
    // DFS : penelusuran jalur mendalam (pakai rekursi, lihat dfsUntil)
    void dfs(int startVertex) {
        vector<bool> visited(V, false);
        dfsUntil(startVertex, visited);
        cout << endl;
    }

    // ---------- FITUR 6 (WAJIB) : Hitung Rute Terpendek & Ongkos Kirim ----------
    // Materi : Shortest Path (Dijkstra)
    // menghitung rute terpendek dari Gudang Pusat (titik 0) ke kota tujuan
    // jarak antar kota dalam km, tarif Rp 4.000/km (TARIF)
    void dijkstra(int source, vector<int>& distance, vector<int>& parent) {
        vector<bool> visited(V, false);
        distance.assign(V, INT_MAX);
        parent.assign(V, -1);
        distance[source] = 0;

        for (int i = 0; i < V; i++) {
            int u = -1;

            // cari titik belum dikunjungi dengan jarak terkecil
            for (int j = 0; j < V; j++) {
                if (!visited[j] &&
                    (u == -1 || distance[j] < distance[u])) {
                    u = j;
                }
            }

            if (u == -1 || distance[u] == INT_MAX)
                break;

            visited[u] = true;

            for (int v = 0; v < V; v++) {
                if (adjMatrix[u][v] != 0 && !visited[v]) {
                    int newDistance = distance[u] + adjMatrix[u][v];

                    if (newDistance < distance[v]) {
                        distance[v] = newDistance;
                        parent[v] = u;
                    }
                }
            }
        }
    }

    void printRute(vector<int>& parent, int tujuan) {
        if (parent[tujuan] == -1) {
            cout << tujuan;
        } else {
            printRute(parent, parent[tujuan]);
            cout << " -> " << tujuan;
        }
    }

    // ---------- FITUR 7 (WAJIB) : Perencanaan Jalur Distribusi Utama ----------
    // Materi : Minimum Spanning Tree (Kruskal)
    // menentukan jalur koneksi minimum yang menghubungkan seluruh kota
    // (titik 0 sampai 9) dengan total jarak dan biaya operasional seminimal
    // mungkin
    void kruskal() {
        vector<Edge> urut = edges;

        sort(urut.begin(), urut.end(),
             [](Edge a, Edge b) {
                 return a.weight < b.weight;
             });

        vector<int> parent(V);

        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }

        int totalWeight = 0;
        int edgeCount = 0;

        cout << "Jalur pada MST:" << endl;

        for (Edge e : urut) {
            int u = e.src;
            int v = e.dest;

            while (parent[u] != u)
                u = parent[u];

            while (parent[v] != v)
                v = parent[v];

            if (u != v) {
                cout << e.src << " - " << e.dest
                     << " : " << e.weight << " km" << endl;

                totalWeight += e.weight;
                parent[u] = v;
                edgeCount++;

                if (edgeCount == V - 1)
                    break;
            }
        }

        if (edgeCount == V - 1) {
            cout << "\nTotal jarak MST : " << totalWeight << " km" << endl;
            cout << "Total biaya operasional : " << totalWeight << " km x "
                 << formatRupiah(TARIF) << " = "
                 << formatRupiah(totalWeight * TARIF) << endl;
        } else {
            cout << "Graf tidak terhubung!" << endl;
        }
    }
};

// =====================================================================
// FITUR 1 (WAJIB) : Urutkan Daftar Paket Berdasarkan Kategori dan Berat/Biaya
// Materi : Sorting
// - pengguna dapat mengurutkan paket berdasarkan kategori (Elektronik,
//   Dokumen, Pakaian, Makanan)
// - pengguna dapat mengurutkan paket berdasarkan biaya pengiriman dari
//   termurah ke termahal (atau sebaliknya)
// algoritma yang dipakai : Merge Sort
// =====================================================================

// mode 1 : kategori A-Z lalu biaya termurah
// mode 2 : biaya termurah ke termahal
// mode 3 : biaya termahal ke termurah
bool harusSebelum(Paket a, Paket b, int mode) {
    if (mode == 1) {
        if (a.kategori != b.kategori) {
            return a.kategori < b.kategori;
        }
        return a.biaya <= b.biaya;
    } else if (mode == 2) {
        return a.biaya <= b.biaya;
    } else {
        return a.biaya >= b.biaya;
    }
}

// fungsi untuk menggabungkan kelompok array
void merge(Paket data[], int left, int mid, int right, int mode) {
    vector<Paket> temp;
    int i = left;
    int j = mid + 1;

    // membandingkan data dari kedua kelompok
    while (i <= mid && j <= right) {
        if (harusSebelum(data[i], data[j], mode)) {
            temp.push_back(data[i]);
            i++;
        } else {
            temp.push_back(data[j]);
            j++;
        }
    }

    // memasukkan sisa data di kiri
    while (i <= mid) {
        temp.push_back(data[i]);
        i++;
    }

    // memasukkan sisa data di kanan
    while (j <= right) {
        temp.push_back(data[j]);
        j++;
    }

    // menyalin ke array semula
    for (int k = 0; k < (int)temp.size(); k++) {
        data[left + k] = temp[k];
    }
}

// fungsi untuk memecah kelompok array
void mergeSort(Paket data[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(data, left, mid, mode);
    mergeSort(data, mid + 1, right, mode);

    merge(data, left, mid, right, mode);
}

// =====================================================================
// FITUR 3 (WAJIB) : Pencarian Paket Berdasarkan Nama Barang / Kategori
// Materi : Searching
// - pengguna dapat mencari paket berdasarkan nama barang / kategori
//   menggunakan Linear Search
// - pengguna dapat mencari paket berdasarkan rentang biaya menggunakan
//   Binary Search (fungsi batasBawah dan batasAtas, data harus terurut)
// =====================================================================

// indeks pertama dengan biaya >= target (data sudah terurut naik)
int batasBawah(Paket data[], int n, int target) {
    int low = 0;
    int high = n;

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (data[mid].biaya < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    return low;
}

// indeks pertama dengan biaya > target (data sudah terurut naik)
int batasAtas(Paket data[], int n, int target) {
    int low = 0;
    int high = n;

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (data[mid].biaya <= target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    return low;
}

// =====================================================================
// MENU : fungsi-fungsi yang dipanggil dari main()
// =====================================================================

// menu FITUR 1 : sorting
void menuSorting(Paket daftar[], int n) {
    Paket urut[MAX];

    cout << "=== Urutkan Daftar Paket ===" << endl;
    cout << "1. Kategori (A-Z), lalu biaya termurah" << endl;
    cout << "2. Biaya termurah ke termahal" << endl;
    cout << "3. Biaya termahal ke termurah" << endl;

    int pilihan = inputAngka("Pilih : ");

    if (pilihan < 1 || pilihan > 3) {
        cout << "Pilihan tidak valid !" << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        urut[i] = daftar[i];
    }

    mergeSort(urut, 0, n - 1, pilihan);

    cout << endl;
    cetakHeader();
    for (int i = 0; i < n; i++) {
        cetakPaket(urut[i]);
    }
}

// menu FITUR 2 : cari paket berdasarkan ID (hash)
void menuCariID(HashTable &ht) {
    int id = inputAngka("Masukkan ID Paket : ");
    Paket hasil;
    int bucket;

    if (ht.search(id, hasil, bucket)) {
        cout << "Data ditemukan pada bucket " << bucket << endl;
        cetakHeader();
        cetakPaket(hasil);
    } else {
        cout << "Paket dengan ID " << id << " tidak ditemukan !" << endl;
    }
}

// menu FITUR 3 : cari paket berdasarkan nama / kategori / rentang biaya
void menuCariNama(Paket daftar[], int n) {
    cout << "=== Cari Paket ===" << endl;
    cout << "1. Nama barang / kategori (Linear Search)" << endl;
    cout << "2. Rentang biaya (Binary Search)" << endl;

    int pilihan = inputAngka("Pilih : ");

    if (pilihan == 1) {
        string kataKunci;

        cout << "Masukkan kata kunci : ";
        getline(cin, kataKunci);
        kataKunci = keHurufKecil(kataKunci);

        bool ditemukan = false;

        for (int i = 0; i < n; i++) {
            string nama = keHurufKecil(daftar[i].nama);
            string kategori = keHurufKecil(daftar[i].kategori);

            if (nama.find(kataKunci) != string::npos ||
                kategori.find(kataKunci) != string::npos) {
                if (!ditemukan) {
                    cout << endl;
                    cetakHeader();
                }
                cetakPaket(daftar[i]);
                ditemukan = true;
            }
        }

        if (!ditemukan) {
            cout << "Data tidak ditemukan !" << endl;
        }
    } else if (pilihan == 2) {
        int minimum = inputAngka("Biaya minimum : ");
        int maksimum = inputAngka("Biaya maksimum : ");

        // binary search butuh data terurut
        Paket urut[MAX];

        for (int i = 0; i < n; i++) {
            urut[i] = daftar[i];
        }
        mergeSort(urut, 0, n - 1, 2);

        int awal = batasBawah(urut, n, minimum);
        int akhir = batasAtas(urut, n, maksimum);

        if (awal >= akhir) {
            cout << "Tidak ada paket pada rentang tersebut !" << endl;
        } else {
            cout << endl;
            cetakHeader();
            for (int i = awal; i < akhir; i++) {
                cetakPaket(urut[i]);
            }
        }
    } else {
        cout << "Pilihan tidak valid !" << endl;
    }
}

// ---------- FITUR 4 (WAJIB) : Manajemen Daftar Pengiriman & Riwayat Transaksi ----------
// Materi : Array & Hash
// - array manifest[] menyimpan ID paket yang dimuat kurir
// - pengguna dapat memilih paket untuk dimasukkan ke muatan, menghapus paket
//   dari muatan, memproses pengiriman, dan melihat riwayat berdasarkan ID
//   Transaksi
// tampil muatan kurir (manifest)
void tampilManifest(HashTable &ht, int manifest[], int jumlahManifest) {
    if (jumlahManifest == 0) {
        cout << "Muatan kurir masih kosong." << endl;
        return;
    }

    int total = 0;
    Paket p;
    int bucket;

    cetakHeader();
    for (int i = 0; i < jumlahManifest; i++) {
        ht.search(manifest[i], p, bucket);
        cetakPaket(p);
        total += p.biaya;
    }

    cout << "\nTotal biaya dasar : " << formatRupiah(total) << endl;
}

// proses pengiriman : hitung ongkir (FITUR 6) lalu simpan transaksi ke hash
void prosesPengiriman(HashTable &ht, HashTransaksi &hashTrx, Graph &graph,
                      int manifest[], int &jumlahManifest, int &idTransaksi) {
    if (jumlahManifest == 0) {
        cout << "Muatan kosong, tidak ada yang diproses." << endl;
        return;
    }

    tampilManifest(ht, manifest, jumlahManifest);

    int tujuan = inputAngka("\nKota tujuan (1-9) : ");

    if (tujuan < 1 || tujuan >= JUMLAH_KOTA) {
        cout << "Tujuan tidak valid !" << endl;
        return;
    }

    vector<int> distance, parent;
    graph.dijkstra(0, distance, parent);

    Transaksi trx;
    Paket p;
    int bucket;

    idTransaksi++;
    trx.id = idTransaksi;
    trx.jumlah = jumlahManifest;
    trx.tujuan = tujuan;
    trx.jarak = distance[tujuan];
    trx.biayaPaket = 0;

    for (int i = 0; i < jumlahManifest; i++) {
        ht.search(manifest[i], p, bucket);
        trx.muatan[i] = p;
        trx.biayaPaket += p.biaya;
    }

    trx.ongkir = trx.jarak * TARIF;
    trx.total = trx.biayaPaket + trx.ongkir;

    hashTrx.insert(trx);
    jumlahManifest = 0;

    cout << "\nPengiriman berhasil diproses !" << endl;
    cout << "ID Transaksi : " << trx.id << endl;
    cout << "Rute         : ";
    graph.printRute(parent, tujuan);
    cout << " (" << trx.jarak << " km)" << endl;
    cout << "Total biaya  : " << formatRupiah(trx.total) << endl;
}

// lihat detail riwayat pengiriman berdasarkan ID Transaksi
void lihatRiwayat(HashTransaksi &hashTrx) {
    int id = inputAngka("Masukkan ID Transaksi : ");
    Transaksi trx;

    if (!hashTrx.search(id, trx)) {
        cout << "Transaksi tidak ditemukan !" << endl;
        return;
    }

    cout << "\nID Transaksi : " << trx.id << endl;
    cout << "Tujuan       : Kota " << trx.tujuan << " (" << trx.jarak << " km)" << endl;
    cout << endl;

    cetakHeader();
    for (int i = 0; i < trx.jumlah; i++) {
        cetakPaket(trx.muatan[i]);
    }

    cout << "\nBiaya paket  : " << formatRupiah(trx.biayaPaket) << endl;
    cout << "Ongkos kirim : " << formatRupiah(trx.ongkir) << endl;
    cout << "Total        : " << formatRupiah(trx.total) << endl;
}

// menu FITUR 4 : tambah / hapus paket muatan, proses pengiriman, riwayat
void menuManifest(HashTable &ht, HashTransaksi &hashTrx, Graph &graph,
                  int manifest[], int &jumlahManifest, int &idTransaksi) {
    int pilihan;

    do {
        system("cls");
        cout << "=== Manajemen Pengiriman & Riwayat ===" << endl;
        cout << "1. Tambah paket ke muatan" << endl;
        cout << "2. Hapus paket dari muatan" << endl;
        cout << "3. Lihat muatan kurir" << endl;
        cout << "4. Proses pengiriman" << endl;
        cout << "5. Lihat riwayat berdasarkan ID Transaksi" << endl;
        cout << "0. Kembali" << endl;

        pilihan = inputAngka("Pilih : ");
        cout << endl;

        if (pilihan == 1) {
            int id = inputAngka("ID Paket : ");
            Paket p;
            int bucket;

            if (!ht.search(id, p, bucket)) {
                cout << "Paket tidak ditemukan !" << endl;
            } else if (jumlahManifest >= MAX) {
                cout << "Muatan sudah penuh !" << endl;
            } else {
                bool sudahAda = false;

                for (int i = 0; i < jumlahManifest; i++) {
                    if (manifest[i] == id) {
                        sudahAda = true;
                    }
                }

                if (sudahAda) {
                    cout << "Paket sudah ada di muatan !" << endl;
                } else {
                    manifest[jumlahManifest] = id;
                    jumlahManifest++;
                    cout << "Paket " << id << " ditambahkan ke muatan." << endl;
                }
            }
        } else if (pilihan == 2) {
            int id = inputAngka("ID Paket : ");
            int posisi = -1;

            for (int i = 0; i < jumlahManifest; i++) {
                if (manifest[i] == id) {
                    posisi = i;
                }
            }

            if (posisi == -1) {
                cout << "Paket tidak ada di muatan !" << endl;
            } else {
                // geser data ke kiri
                for (int i = posisi; i < jumlahManifest - 1; i++) {
                    manifest[i] = manifest[i + 1];
                }
                jumlahManifest--;
                cout << "Paket " << id << " dihapus dari muatan." << endl;
            }
        } else if (pilihan == 3) {
            tampilManifest(ht, manifest, jumlahManifest);
        } else if (pilihan == 4) {
            prosesPengiriman(ht, hashTrx, graph, manifest, jumlahManifest, idTransaksi);
        } else if (pilihan == 5) {
            lihatRiwayat(hashTrx);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid !" << endl;
        }

        if (pilihan != 0) {
            cout << endl;
            system("pause");
        }
    } while (pilihan != 0);
}

// menu FITUR 6 : rute terpendek & ongkos kirim dari Gudang Pusat (titik 0)
void menuRuteTerpendek(Graph &graph) {
    int tujuan = inputAngka("Kota tujuan (1-9) : ");

    if (tujuan < 1 || tujuan >= JUMLAH_KOTA) {
        cout << "Tujuan tidak valid !" << endl;
        return;
    }

    vector<int> distance, parent;
    graph.dijkstra(0, distance, parent);

    cout << "\nRute terpendek : ";
    graph.printRute(parent, tujuan);
    cout << endl;
    cout << "Jarak          : " << distance[tujuan] << " km" << endl;
    cout << "Ongkos kirim   : " << distance[tujuan] << " km x "
         << formatRupiah(TARIF) << " = "
         << formatRupiah(distance[tujuan] * TARIF) << endl;
}

int main() {
    system("cls");

    // data paket (tabel Data Paket pada soal)
    Paket daftar[MAX] = {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000},
        {103, "Keyboard Mechanical", "Elektronik", 25000},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
        {105, "Printer Inkjet", "Elektronik", 75000},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
        {107, "Ijazah & Transkrip", "Dokumen", 18000},
        {108, "Sertifikat Tanah", "Dokumen", 22000},
        {109, "Buku Katalog Produk", "Dokumen", 12000},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
        {111, "Jaket Denim Tebal", "Pakaian", 28000},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
        {114, "Tas Ransel Gunung", "Pakaian", 40000},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
        {117, "Kue Kering Lebaran", "Makanan", 30000},
        {118, "Madu Hutan Murni", "Makanan", 26000},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000}
    };
    int n = 20;

    HashTable ht;
    for (int i = 0; i < n; i++) {
        ht.insert(daftar[i]);
    }

    HashTransaksi hashTrx;

    // graf jaringan cabang (titik 0 = Gudang Pusat), bobot = jarak dalam km
    Graph graph(JUMLAH_KOTA);

    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 6);
    graph.addEdge(0, 3, 5);
    graph.addEdge(1, 4, 7);
    graph.addEdge(1, 5, 3);
    graph.addEdge(2, 3, 2);
    graph.addEdge(2, 6, 8);
    graph.addEdge(3, 5, 6);
    graph.addEdge(3, 6, 4);
    graph.addEdge(4, 7, 5);
    graph.addEdge(4, 8, 9);
    graph.addEdge(5, 7, 4);
    graph.addEdge(5, 9, 10);
    graph.addEdge(6, 9, 3);
    graph.addEdge(7, 8, 2);
    graph.addEdge(8, 9, 6);

    int manifest[MAX];
    int jumlahManifest = 0;
    int idTransaksi = 1000;
    int pilihan;

    do {
        system("cls");
        cout << "=========================================" << endl;
        cout << "          FASTTRACK LOGISTICS" << endl;
        cout << "=========================================" << endl;
        cout << "1. Urutkan daftar paket" << endl;
        cout << "2. Cari paket berdasarkan ID" << endl;
        cout << "3. Cari paket berdasarkan nama / kategori / biaya" << endl;
        cout << "4. Manajemen pengiriman & riwayat transaksi" << endl;
        cout << "5. Penelusuran jaringan cabang (BFS & DFS)" << endl;
        cout << "6. Rute terpendek & ongkos kirim" << endl;
        cout << "7. Perencanaan jalur distribusi utama (MST)" << endl;
        cout << "0. Keluar" << endl;

        pilihan = inputAngka("Pilih menu : ");
        cout << endl;

        switch (pilihan) {
            // fitur 1
            case 1:
                menuSorting(daftar, n);
                break;
            // fitur 2
            case 2:
                menuCariID(ht);
                break;
            // fitur 3
            case 3:
                menuCariNama(daftar, n);
                break;
            // fitur 4
            case 4:
                menuManifest(ht, hashTrx, graph, manifest, jumlahManifest, idTransaksi);
                break;
            // fitur 5
            case 5:
                cout << "BFS dari Gudang Pusat : ";
                graph.bfs(0);
                cout << "DFS dari Gudang Pusat : ";
                graph.dfs(0);
                break;
            // fitur 6
            case 6:
                menuRuteTerpendek(graph);
                break;
            // fitur 7
            case 7:
                graph.kruskal();
                break;
            case 0:
                cout << "Terima kasih !" << endl;
                break;
            default:
                cout << "Pilihan tidak valid !" << endl;
        }

        if (pilihan != 0 && pilihan != 4) {
            cout << endl;
            system("pause");
        }
    } while (pilihan != 0);

    return 0;
}
