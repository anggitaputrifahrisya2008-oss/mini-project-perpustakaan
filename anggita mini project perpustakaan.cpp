#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Buku {
    string id, judul, pengarang, penerbit;
    int tersedia;   // 1 = tersedia, 0 = dipinjam
    int milikSaya;  // 1 = dipinjam siswa 007
};
Buku buku[4] = {
    {"01", "judul1", "pengarang1", "penerbit1", 1, 0},
    {"02", "judul2", "pengarang2", "penerbit2", 0, 1},
    {"03", "judul3", "pengarang3", "penerbit3", 0, 0},
    {"04", "judul4", "pengarang4", "penerbit4", 0, 1}};

// cari buku berdasarkan id, hasilnya urutan di array (-1 kalau tidak ada)
int cariBuku(string id) {
    for (int i = 0; i < 4; i++)
        if (buku[i].id == id) return i;
    return -1;
}
int main() {
    char pilihan = ' ';
    string id;
    int n, jumlah;
    cout << "Selamat datang di perpustakaan sekolah!\n";
    while (pilihan != 'L') {
        cout << "Pilihan menu:\n";
        cout << "1. Lihat tabel ('T')\n";
        cout << "2. Lihat pinjaman saya ('S')\n";
        cout << "3. Pinjam buku ('P')\n";
        cout << "4. Kembalikan buku ('K')\n";
        cout << "5. Keluar ('L')\n";
        cout << "Your input: ";
        cin >> pilihan;

        jumlah = 0;  // hitung buku yang sedang dipinjam siswa 007
        for (int i = 0; i < 4; i++) jumlah += buku[i].milikSaya;

        if (pilihan == 'T') {
            cout << "ID | JUDUL | PENGARANG | PENERBIT | TERSEDIA\n";
            cout << "-----------------------------------------------\n";
            for (int i = 0; i < 4; i++)
                cout << buku[i].id << " | " << buku[i].judul << " | " << buku[i].pengarang
                     << " | " << buku[i].penerbit << " | " << buku[i].tersedia << "\n";
        }
        else if (pilihan == 'S') {
            cout << "Nomor siswa 007 sedang meminjam buku";
            for (int i = 0; i < 4; i++)
                if (buku[i].milikSaya == 1) cout << " " << buku[i].id;
            cout << "\n";
        }
        else if (pilihan == 'P') {
            if (jumlah >= 2) {
                cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
            } else {
                cout << "Tulis ID buku yang akan dipinjam:\nYour input: ";
                cin >> id;
                n = cariBuku(id);
                if (n == -1) cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n";
                else if (buku[n].tersedia == 0) cout << "Mohon maaf buku sedang dipinjam.\n";
                else {
                    buku[n].tersedia = 0;
                    buku[n].milikSaya = 1;
                    cout << "Siswa 007 telah berhasil meminjam buku " << id << "\n";
                }
            }
        }
        else if (pilihan == 'K') {
            cout << "Tulis ID buku yang akan dikembalikan:\nYour input: ";
            cin >> id;
            n = cariBuku(id);
            if (n == -1 || buku[n].milikSaya == 0) cout << "Anda tidak sedang meminjam buku " << id << "\n";
            else {
                buku[n].tersedia = 1;
                buku[n].milikSaya = 0;
                cout << "Siswa 007 telah berhasil mengembalikan buku " << id << "\n";
            }
        }
        else if (pilihan == 'L') cout << "Program ditutup\n\nTerima kasih\n";
        else cout << "Input tidak ada di pilihan menu\n";
    }
    return 0;
}