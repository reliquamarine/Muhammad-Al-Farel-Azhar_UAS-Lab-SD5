#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct pelanggan {
    string nama;
    int berat;
    string jenis_layanan;
    int proses;
    int kedatangan;

    void waktuProses(int mnt_reg, int mnt_exp) {
        if (jenis_layanan == "express") {
            proses = static_cast<int>(berat * mnt_exp);
        } else if (jenis_layanan == "reguler") {
            proses = static_cast<int>(berat * mnt_reg);
        }
    }
};

bool prioritas(const pelanggan & a, const pelanggan& b) {
    if (a.jenis_layanan != b.jenis_layanan) {
        return a.jenis_layanan == "express";
    }

    return a.kedatangan < b.kedatangan;
}

int main() {
    system("cls");
    int n;
    const int mnt_reg = 10;
    const int mnt_exp = 5;

    cout << "Masukkan jumlah pelanggan (n): ";
    if (!(cin >> n) || n <= 0) {
        cout << "Jumlah pelanggan tidak valid!" << endl;
        
        return 1;
    }

    vector<pelanggan> antri;
    
    for (int i = 0; i < n; i++) {
        pelanggan p;
        cout << "Data pelanggan ke-" << (i+1) << ":" << endl;
        cout << "Nama: "; cin >> p.nama;
        cout << "Berat: "; cin >> p.berat;
        cout << "Jenis layanan: "; cin >> p.jenis_layanan;

        p.kedatangan = i + 1;
        p.waktuProses(mnt_reg, mnt_exp);
        antri.push_back(p);
    }

    sort(antri.begin(), antri.end(), prioritas);

    cout << "Urutan pemrosesan: " << endl;
    for (const auto& p : antri) {
        cout << "- " << p.nama << ", (" << p.proses << " menit)" << endl;
    }

    int total_waktu = 0;
    for (const auto& p : antri) {
        total_waktu += p.proses;
    }

    return 0;
}