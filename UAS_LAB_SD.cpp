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