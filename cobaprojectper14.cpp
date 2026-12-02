#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>
using namespace std;

struct buku {
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

struct siswa {
    string nomor;
    vector<string> pinjaman;
};

const int max_Pinjam = 2; // maksimal pinjaman 2 buku

void tampilkanmenu() {
    cout << "Pilihan menu: \n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "\n========================================\n";
    cout << "Your input: ";
}

void tampilkantabel(map<string, buku>& daftar) {
    cout << "\n ID | JUDUL  | PENGARANG  | PENERBIT   | TERSEDIA\n";
    cout << " ------------------------------------------------\n";
    for (auto& p : daftar) {
        cout << " " << p.first << " | "
             << p.second.judul << " | "
             << p.second.pengarang << " | "
             << p.second.penerbit << " |     "
             << p.second.tersedia << "\n";
    }
    cout << "\n";
}

void lihatpinjaman(const siswa& s) {
    cout << "Nomor siswa: " << s.nomor << " sedang meminjam buku ";
    if (s.pinjaman.empty()) {
        cout << "( - tidak ada)";
    }
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (i > 0) cout << ", ";
        cout << s.pinjaman[i];
    }
    cout << "\n\n";
}

void pinjamanbuku(map<string, buku>& daftar, siswa& s) {
    if ((int)s.pinjaman.size() >= max_Pinjam) {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi\n\n";
        return;
    }

    string id;
    cout << "Masukan nomor ID yang akan dipinjam: \nYour input: ";
    cin >> id;

    auto it = daftar.find(id);
    if (it == daftar.end()) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n\n";
    }
    else if (!it->second.tersedia) {
        cout << "Mohon maaf buku sedang dipinjam\n\n";
    }
    else {
        it->second.tersedia = false;
        s.pinjaman.push_back(id);
        cout << "Siswa " << s.nomor << " telah berhasil meminjam buku " << id << "\n\n";
    }
}

void kembalikanBuku(map<string, buku>& daftar, siswa& s) {
    string id;
    cout << "Tulis ID buku yang akan dikembalikan: \nYour input: ";
    cin >> id;

    // mencari id di daftar pinjaman siswa
    auto pos = find(s.pinjaman.begin(), s.pinjaman.end(), id);
    if (pos == s.pinjaman.end()) {
        cout << "Buku " << id << " tidak sedang anda pinjam \n\n";
    }
    else {
        s.pinjaman.erase(pos);
        daftar[id].tersedia = true;
        cout << "Siswa " << s.nomor << " telah berhasil mengembalikan buku " << id << "\n\n";
    }
}

int main() {
    map<string, buku> daftar;
    daftar["01"] = {"judul1", "pengarang1", "penerbit1", true};
    daftar["02"] = {"judul2", "pengarang2", "penerbit2", false};
    daftar["03"] = {"judul3", "pengarang3", "penerbit3", false};
    daftar["04"] = {"judul4", "pengarang4", "penerbit4", false};

    // Siswa 007 sedang meminjam buku 02 dan 04
    siswa murid;
    murid.nomor = "007";
    murid.pinjaman = {"02", "04"};

    cout << "\n========================================\n";
    cout << "Selamat datang di perpustakaan sekolah!\n";
    cout << "========================================\n\n";

    while (true) {
        tampilkanmenu();
        string input;
        cin >> input;
        char pilihan = toupper(input[0]);
        if (input.size() != 1) pilihan = '?'; // lebih dari 1 huruf = tidak valid

        if (pilihan == 'T') {
            tampilkantabel(daftar);
        }
        else if (pilihan == 'S') {
            lihatpinjaman(murid);
        }
        else if (pilihan == 'P') {
            pinjamanbuku(daftar, murid);
        }
        else if (pilihan == 'K') {
            kembalikanBuku(daftar, murid);
        }
        else if (pilihan == 'L') {
            cout << "Program ditutup \n\nTerimakasih \n";
            break;
        }
        else {
            cout << "Pilihan tidak ada di pilihan menu\n\n";
        }
    }
    return 0;
}