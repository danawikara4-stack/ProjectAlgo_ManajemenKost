#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// =============================================
// STRUCT & KONSTANTA
// =============================================

const int MAKS = 100;

struct Kamar {
    int    nomor;
    double harga;
    string status; // "kosong" / "terisi"
};

struct Penghuni {
    int    id;
    string nama;
    string noHp;
    int    noKamar;
    bool   aktif;
};

struct Bayar {
    int    idPenghuni;
    string bulan;
    string status; // "lunas" / "belum"
};

// =============================================
// DATA GLOBAL
// =============================================

Kamar    kamar[MAKS];
Penghuni penghuni[MAKS];
Bayar    bayar[MAKS];

int jmlKamar    = 0;
int jmlPenghuni = 0;
int jmlBayar    = 0;

// =============================================
// FUNGSI BANTU
// =============================================

void garis()  { for (int i = 0; i < 55; i++) cout << '-'; cout << '\n'; }
void bintang() { for (int i = 0; i < 55; i++) cout << '='; cout << '\n'; }

// =============================================
// FILE HANDLING
// =============================================

void simpan() {
    // Simpan kamar
    ofstream fk("kamar.dat");
    fk << jmlKamar << '\n';
    for (int i = 0; i < jmlKamar; i++)
        fk << kamar[i].nomor << '\n' << kamar[i].harga << '\n' << kamar[i].status << '\n';
    fk.close();

    // Simpan penghuni
    ofstream fp("penghuni.dat");
    fp << jmlPenghuni << '\n';
    for (int i = 0; i < jmlPenghuni; i++)
        fp << penghuni[i].id     << '\n' << penghuni[i].nama  << '\n'
           << penghuni[i].noHp   << '\n' << penghuni[i].noKamar << '\n'
           << penghuni[i].aktif  << '\n';
    fp.close();

    // Simpan pembayaran
    ofstream fb("bayar.dat");
    fb << jmlBayar << '\n';
    for (int i = 0; i < jmlBayar; i++)
        fb << bayar[i].idPenghuni << '\n' << bayar[i].bulan << '\n' << bayar[i].status << '\n';
    fb.close();

    cout << "  Data tersimpan.\n";
}

void load() {
    ifstream fk("kamar.dat");
    if (fk.is_open()) {
        fk >> jmlKamar;
        for (int i = 0; i < jmlKamar; i++)
            fk >> kamar[i].nomor >> kamar[i].harga >> kamar[i].status;
        fk.close();
    }

    ifstream fp("penghuni.dat");
    if (fp.is_open()) {
        fp >> jmlPenghuni;
        for (int i = 0; i < jmlPenghuni; i++)
            fp >> penghuni[i].id >> penghuni[i].nama >> penghuni[i].noHp
               >> penghuni[i].noKamar >> penghuni[i].aktif;
        fp.close();
    }

    ifstream fb("bayar.dat");
    if (fb.is_open()) {
        fb >> jmlBayar;
        for (int i = 0; i < jmlBayar; i++)
            fb >> bayar[i].idPenghuni >> bayar[i].bulan >> bayar[i].status;
        fb.close();
    }
}

// =============================================
// MODUL KAMAR
// =============================================

void tambahKamar() {
    if (jmlKamar >= MAKS) { cout << "  Data penuh!\n"; return; }

    cout << "  No Kamar  : "; cin >> kamar[jmlKamar].nomor;

    // Cek nomor kamar duplikat (linear search)
    for (int i = 0; i < jmlKamar; i++) {
        if (kamar[i].nomor == kamar[jmlKamar].nomor) {
            cout << "  Nomor sudah ada!\n"; return;
        }
    }

    cout << "  Harga/bln : Rp "; cin >> kamar[jmlKamar].harga;
    kamar[jmlKamar].status = "kosong";
    jmlKamar++;
    cout << "  Kamar ditambahkan.\n";
}

void tampilKamar() {
    if (jmlKamar == 0) { cout << "  Belum ada data kamar.\n"; return; }
    bintang();
    cout << left << setw(10) << "No Kamar" << setw(18) << "Harga/bln" << "Status\n";
    garis();
    for (int i = 0; i < jmlKamar; i++) {
        cout << left << setw(10) << kamar[i].nomor
             << "Rp " << setw(15) << fixed << setprecision(0) << kamar[i].harga
             << kamar[i].status << '\n';
    }
    bintang();
}

void hapusKamar() {
    int no; cout << "  No Kamar: "; cin >> no;
    for (int i = 0; i < jmlKamar; i++) {
        if (kamar[i].nomor == no) {
            if (kamar[i].status == "terisi") { cout << "  Kamar masih terisi!\n"; return; }
            for (int j = i; j < jmlKamar - 1; j++) kamar[j] = kamar[j+1];
            jmlKamar--;
            cout << "  Kamar dihapus.\n"; return;
        }
    }
    cout << "  Kamar tidak ditemukan.\n";
}

// =============================================
// MODUL PENGHUNI
// =============================================

void tambahPenghuni() {
    if (jmlPenghuni >= MAKS) { cout << "  Data penuh!\n"; return; }

    // Cari kamar kosong otomatis
    int idxKamar = -1;
    for (int i = 0; i < jmlKamar; i++) {
        if (kamar[i].status == "kosong") { idxKamar = i; break; }
    }
    if (idxKamar == -1) { cout << "  Tidak ada kamar kosong.\n"; return; }

    cout << "  ID       : "; cin >> penghuni[jmlPenghuni].id;

    // Cek ID duplikat
    for (int i = 0; i < jmlPenghuni; i++) {
        if (penghuni[i].id == penghuni[jmlPenghuni].id) {
            cout << "  ID sudah dipakai!\n"; return;
        }
    }

    cin.ignore();
    cout << "  Nama     : "; getline(cin, penghuni[jmlPenghuni].nama);
    cout << "  No HP    : "; getline(cin, penghuni[jmlPenghuni].noHp);

    penghuni[jmlPenghuni].noKamar = kamar[idxKamar].nomor;
    penghuni[jmlPenghuni].aktif   = true;
    kamar[idxKamar].status        = "terisi";
    jmlPenghuni++;

    cout << "  Penghuni masuk ke kamar " << kamar[idxKamar].nomor << ".\n";
}

void tampilPenghuni() {
    if (jmlPenghuni == 0) { cout << "  Belum ada data penghuni.\n"; return; }
    bintang();
    cout << left << setw(6) << "ID" << setw(20) << "Nama"
         << setw(15) << "No HP" << setw(8) << "Kamar" << "Status\n";
    garis();
    for (int i = 0; i < jmlPenghuni; i++) {
        cout << left << setw(6) << penghuni[i].id << setw(20) << penghuni[i].nama
             << setw(15) << penghuni[i].noHp << setw(8) << penghuni[i].noKamar
             << (penghuni[i].aktif ? "Aktif" : "Nonaktif") << '\n';
    }
    bintang();
}

void editPenghuni() {
    int id; cout << "  ID Penghuni: "; cin >> id;
    for (int i = 0; i < jmlPenghuni; i++) {
        if (penghuni[i].id == id) {
            cin.ignore();
            cout << "  Nama baru  : "; getline(cin, penghuni[i].nama);
            cout << "  No HP baru : "; getline(cin, penghuni[i].noHp);
            cout << "  Data diperbarui.\n"; return;
        }
    }
    cout << "  Penghuni tidak ditemukan.\n";
}

void hapusPenghuni() {
    int id; cout << "  ID Penghuni: "; cin >> id;
    for (int i = 0; i < jmlPenghuni; i++) {
        if (penghuni[i].id == id) {
            // Kembalikan kamar jadi kosong
            for (int j = 0; j < jmlKamar; j++) {
                if (kamar[j].nomor == penghuni[i].noKamar) {
                    kamar[j].status = "kosong"; break;
                }
            }
            for (int j = i; j < jmlPenghuni - 1; j++) penghuni[j] = penghuni[j+1];
            jmlPenghuni--;
            cout << "  Penghuni dihapus, kamar dikembalikan.\n"; return;
        }
    }
    cout << "  Penghuni tidak ditemukan.\n";
}

// =============================================
// MODUL PEMBAYARAN
// =============================================

void inputBayar() {
    if (jmlBayar >= MAKS) { cout << "  Data penuh!\n"; return; }

    cout << "  ID Penghuni : "; cin >> bayar[jmlBayar].idPenghuni;

    // Validasi penghuni aktif
    bool ada = false;
    for (int i = 0; i < jmlPenghuni; i++) {
        if (penghuni[i].id == bayar[jmlBayar].idPenghuni && penghuni[i].aktif) {
            ada = true; break;
        }
    }
    if (!ada) { cout << "  ID tidak ditemukan / tidak aktif.\n"; return; }

    cin.ignore();
    cout << "  Bulan (cth: Jan-2025) : "; getline(cin, bayar[jmlBayar].bulan);
    cout << "  Status (lunas/belum)  : "; getline(cin, bayar[jmlBayar].status);
    jmlBayar++;
    cout << "  Data pembayaran disimpan.\n";
}

void tampilBayar() {
    if (jmlBayar == 0) { cout << "  Belum ada data pembayaran.\n"; return; }
    bintang();
    cout << left << setw(14) << "ID Penghuni" << setw(16) << "Bulan" << "Status\n";
    garis();
    for (int i = 0; i < jmlBayar; i++) {
        cout << left << setw(14) << bayar[i].idPenghuni
             << setw(16) << bayar[i].bulan << bayar[i].status << '\n';
    }
    bintang();
}

void hapusBayar() {
    int id; string bln;
    cout << "  ID Penghuni : "; cin >> id;
    cin.ignore();
    cout << "  Bulan       : "; getline(cin, bln);
    for (int i = 0; i < jmlBayar; i++) {
        if (bayar[i].idPenghuni == id && bayar[i].bulan == bln) {
            for (int j = i; j < jmlBayar - 1; j++) bayar[j] = bayar[j+1];
            jmlBayar--;
            cout << "  Data dihapus.\n"; return;
        }
    }
    cout << "  Data tidak ditemukan.\n";
}

void statistik() {
    // Hitung pemasukan dari pembayaran lunas
    double total = 0;
    int aktif = 0;
    for (int i = 0; i < jmlPenghuni; i++)
        if (penghuni[i].aktif) aktif++;

    for (int i = 0; i < jmlBayar; i++) {
        if (bayar[i].status == "lunas") {
            for (int p = 0; p < jmlPenghuni; p++) {
                if (penghuni[p].id == bayar[i].idPenghuni) {
                    for (int k = 0; k < jmlKamar; k++) {
                        if (kamar[k].nomor == penghuni[p].noKamar) {
                            total += kamar[k].harga; break;
                        }
                    }
                    break;
                }
            }
        }
    }

    bintang();
    cout << "  STATISTIK KOST\n";
    garis();
    cout << "  Total Kamar          : " << jmlKamar << '\n'
         << "  Total Penghuni Aktif : " << aktif    << '\n'
         << "  Total Pemasukan      : Rp "
         << fixed << setprecision(0) << total       << '\n';
    bintang();
}

// =============================================
// SEARCHING (Linear Search)
// =============================================

void cariPenghuni() {
    int id; cout << "  ID Penghuni: "; cin >> id;
    for (int i = 0; i < jmlPenghuni; i++) {
        if (penghuni[i].id == id) {
            garis();
            cout << "  ID    : " << penghuni[i].id     << '\n'
                 << "  Nama  : " << penghuni[i].nama   << '\n'
                 << "  No HP : " << penghuni[i].noHp   << '\n'
                 << "  Kamar : " << penghuni[i].noKamar << '\n'
                 << "  Status: " << (penghuni[i].aktif ? "Aktif" : "Nonaktif") << '\n';
            garis(); return;
        }
    }
    cout << "  Penghuni tidak ditemukan.\n";
}

void cariKamar() {
    int no; cout << "  No Kamar: "; cin >> no;
    for (int i = 0; i < jmlKamar; i++) {
        if (kamar[i].nomor == no) {
            garis();
            cout << "  No Kamar : " << kamar[i].nomor  << '\n'
                 << "  Harga    : Rp " << fixed << setprecision(0) << kamar[i].harga << '\n'
                 << "  Status   : " << kamar[i].status << '\n';
            garis(); return;
        }
    }
    cout << "  Kamar tidak ditemukan.\n";
}

// =============================================
// SORTING (Bubble Sort)
// =============================================

void sortPenghuni() {
    for (int i = 0; i < jmlPenghuni - 1; i++)
        for (int j = 0; j < jmlPenghuni - i - 1; j++)
            if (penghuni[j].nama > penghuni[j+1].nama) {
                Penghuni tmp   = penghuni[j];
                penghuni[j]    = penghuni[j+1];
                penghuni[j+1]  = tmp;
            }
    cout << "  Penghuni diurutkan A-Z.\n";
    tampilPenghuni();
}

void sortKamar() {
    for (int i = 0; i < jmlKamar - 1; i++)
        for (int j = 0; j < jmlKamar - i - 1; j++)
            if (kamar[j].harga > kamar[j+1].harga) {
                Kamar tmp  = kamar[j];
                kamar[j]   = kamar[j+1];
                kamar[j+1] = tmp;
            }
    cout << "  Kamar diurutkan dari termurah.\n";
    tampilKamar();
}

// =============================================
// MENU
// =============================================

void menuKamar() {
    int p;
    do {
        cout << "\n  [KAMAR]\n  1. Tambah\n  2. Tampil\n  3. Hapus\n  0. Kembali\n  Pilih: ";
        cin >> p;
        if      (p == 1) tambahKamar();
        else if (p == 2) tampilKamar();
        else if (p == 3) hapusKamar();
    } while (p != 0);
}

void menuPenghuni() {
    int p;
    do {
        cout << "\n  [PENGHUNI]\n  1. Tambah\n  2. Tampil\n  3. Edit\n  4. Hapus\n  0. Kembali\n  Pilih: ";
        cin >> p;
        if      (p == 1) tambahPenghuni();
        else if (p == 2) tampilPenghuni();
        else if (p == 3) editPenghuni();
        else if (p == 4) hapusPenghuni();
    } while (p != 0);
}

void menuBayar() {
    int p;
    do {
        cout << "\n  [PEMBAYARAN]\n  1. Input\n  2. Tampil\n  3. Hapus\n  4. Statistik\n  0. Kembali\n  Pilih: ";
        cin >> p;
        if      (p == 1) inputBayar();
        else if (p == 2) tampilBayar();
        else if (p == 3) hapusBayar();
        else if (p == 4) statistik();
    } while (p != 0);
}

void menuCari() {
    int p;
    do {
        cout << "\n  [PENCARIAN]\n  1. Cari Penghuni\n  2. Cari Kamar\n  0. Kembali\n  Pilih: ";
        cin >> p;
        if      (p == 1) cariPenghuni();
        else if (p == 2) cariKamar();
    } while (p != 0);
}

void menuSort() {
    int p;
    do {
        cout << "\n  [SORTING]\n  1. Penghuni (A-Z)\n  2. Kamar (termurah)\n  0. Kembali\n  Pilih: ";
        cin >> p;
        if      (p == 1) sortPenghuni();
        else if (p == 2) sortKamar();
    } while (p != 0);
}

// =============================================
// MAIN
// =============================================

int main() {
    load();

    int p;
    do {
        bintang();
        cout << "     SISTEM MANAJEMEN KOST\n";
        bintang();
        cout << "  1. Kelola Kamar\n"
             << "  2. Kelola Penghuni\n"
             << "  3. Pembayaran\n"
             << "  4. Pencarian\n"
             << "  5. Sorting\n"
             << "  6. Simpan Data\n"
             << "  7. Keluar\n";
        bintang();
        cout << "  Pilih: "; cin >> p;

        if      (p == 1) menuKamar();
        else if (p == 2) menuPenghuni();
        else if (p == 3) menuBayar();
        else if (p == 4) menuCari();
        else if (p == 5) menuSort();
        else if (p == 6) simpan();
        else if (p == 7) { simpan(); cout << "  Sampai jumpa!\n"; }
    } while (p != 7);

    return 0;
}
