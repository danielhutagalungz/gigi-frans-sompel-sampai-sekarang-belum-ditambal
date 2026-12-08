Kelompok : Gigi frans sompel sampai sekarang belum ditambal  
Anggota kelompok :  
- Aditya Nugraha (251401065)
- Febrian Al-Katammi (251401071)
- Daniel Audrey Juanito Hutagalung (251401089)
- Rafly Syahputra (251401122)
- Frans Eikel Martogi Simanullang (251401134)

  FastTrack Logistics adalah program berbasis console (C++) untuk mensimulasikan sistem manajemen pengiriman barang pada perusahaan ekspedisi. Program ini mengelola data paket, menghitung rute dan ongkos kirim antar kota, serta menyimpan riwayat transaksi. Selain berfungsi sebagai aplikasi logistik sederhana, program ini juga menerapkan berbagai materi Struktur Data dalam satu sistem terpadu.

Alur Kerja Fitur Pengiriman
1. Pengguna memilih paket berdasarkan ID untuk dimasukkan ke muatan kurir. Program menolak ID yang tidak ada, paket duplikat, dan muatan yang sudah penuh (maksimal 20).  
2. Saat memproses pengiriman, pengguna memilih kota tujuan (1-9).  
3. Program menjalankan Dijkstra untuk mendapat jarak terpendek, lalu menghitung:  
 - Ongkos kirim = jarak x Rp 4.000  
 - Total biaya = total biaya dasar paket + ongkos kirim  
4. Transaksi disimpan ke hash table dengan ID Transaksi yang dimulai dari 1001, dan muatan dikosongkan kembali.  
5. Riwayat dapat dilihat kapan saja dengan memasukkan ID Transaksi.  
  
Komponen Pendukung  
- HashTable dan HashTransaksi: dua kelas hash table dengan fungsi key % 11 dan penanganan tabrakan memakai chaining (list).  
- Graph: kelas graf tak berarah berbasis adjacency matrix yang juga menyimpan daftar edge untuk Kruskal.  
- formatRupiah(): mengubah angka menjadi format mata uang, misalnya 45000 menjadi Rp 45.000.  
- inputAngka(): validasi input agar program tidak error bila pengguna memasukkan huruf.  
- cetakHeader() dan cetakPaket(): menampilkan data dalam bentuk tabel yang rapi.  
  
Catatan Teknis
- Menu utama berbentuk perulangan do-while yang berhenti saat pengguna memilih 0.  
Program memakai system("cls") dan system("pause"), sehingga hanya berjalan sempurna di Windows. Di Linux/macOS perlu diganti clear atau dihapus.  
Terdapat 3 struct utama: Paket, Transaksi, dan Edge.  
  

**Ringkasan**  
Program ini adalah aplikasi simulasi logistik yang menggabungkan Sorting, Searching, Hash Table, Array, Graph Traversal (BFS/DFS), Shortest Path (Dijkstra), dan Minimum Spanning Tree (Kruskal) dalam satu menu interaktif. Hasilnya adalah sistem yang bisa mengurutkan dan mencari paket, memproses pengiriman beserta ongkosnya, dan merencanakan jaringan distribusi antar cabang.


Link Vidio: https://youtu.be/4Hq86WAYLMw
