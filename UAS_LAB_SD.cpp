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
