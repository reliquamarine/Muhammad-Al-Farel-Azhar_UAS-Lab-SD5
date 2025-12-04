#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int Search(const vector<int>& arr, int n, int x) {
    int rendah = 0, tinggi = n - 1;

    while (rendah <= tinggi && x >= arr[rendah] && x <= arr[tinggi]) {

        long long pos = rendah + (static_cast<long long>(tinggi - rendah) * (x - arr[rendah])) / (arr[tinggi] - arr[rendah]);

        if (arr[pos] == x) {
            return pos; 
        }

        if (arr[pos] < x) {
            rendah = pos + 1; 
        } else {
            tinggi = pos - 1; 
        }
    }
    return -1; 
}

void cariTempatDuduk(const vector<int>& arr, int n, int x) {
    auto it = lower_bound(arr.begin(), arr.end(), x);
    int index = static_cast<int>(it - arr.begin());

    cout << "Status Ketersediaan: TIDAK TERSEDIA" << endl;
    cout << "Opsi kursi terdekat yang tersedia:" << endl;

    bool cari_saran = false;

    if (index > 0) {
        cout << "- Kursi: " << arr[index - 1] << endl;
        cari_saran = true;
    }

    if (index < n) {

        if (arr[index] != x) { 
             cout << "- Kursi: " << arr[index] << endl;
             cari_saran = true;
        }
    }
    
    if (!cari_saran && n > 0) {
        if (x < arr[0]) {
            cout << "- Kursi: " << arr[0] << endl;
        } else if (x > arr[n-1]) {
             cout << "- Kursi: " << arr[n-1] << endl;
        }
    } else if (!cari_saran) {
        cout << "Tidak ada kursi yang tersedia sama sekali." << endl;
    }
}

int main() {
    system("cls");
    
    int n;
    cout << "Masukkan jumlah kursi tersedia (n): ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Input jumlah kursi tidak valid." << endl;
        return 1;
    }

    vector<int> kursiTersedia(n);
    cout << "Masukkan " << n << " nomor kursi tersedia (terurut ascending): ";
    for (int i = 0; i < n; ++i) {
        cin >> kursiTersedia[i];
    }

    int cariKursi;
    cout << "Masukkan nomor kursi yang dicari (1-200): ";
    cin >> cariKursi;

    if (cariKursi < 1 || cariKursi > 200) {
        cout << "Nomor kursi yang dicari di luar rentang 1-200." << endl;
        return 1;
    }
    
    int index = Search(kursiTersedia, n, cariKursi);

    if (index != -1) {
        cout << "\nNomor Kursi yang Dicari: " << cariKursi << endl;
        cout << "Status Ketersediaan: TERSEDIA" << endl;
        cout << "Posisi Index (0-based): " << index << endl;
        cout << "Nomor Kursi: " << kursiTersedia[index] << endl;
    } else {
        cout << "\nNomor Kursi yang Dicari: " << cariKursi << endl;
        cariTempatDuduk(kursiTersedia, n, cariKursi);
    }

    return 0;
}