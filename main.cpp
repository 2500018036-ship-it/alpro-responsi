#include <iostream>
using namespace std;

const int MAX_TUGAS = 100;
const int MAX_CHAR = 50;

struct Tugas {
    char namaTugas[MAX_CHAR];
    char mataKuliah[MAX_CHAR];
    char deadline[MAX_CHAR];
    bool selesai;
};

struct User {
    char nama[MAX_CHAR];
    char nim[MAX_CHAR];
};

class TaskKu {
private:
    Tugas daftarTugas[MAX_TUGAS];
    int jumlahTugas;
    User userAktif;

    int panjangString(const char str[]) {
        int len = 0;
        while (str[len] != '\0') {
            len++;
        }
        return len;
    }

    void salinString(char tujuan[], const char sumber[]) {
        int i = 0;
        while (sumber[i] != '\0') {
            tujuan[i] = sumber[i];
            i++;
        }
        tujuan[i] = '\0';
    }

    char kecilkan(char c) {
        if (c >= 'A' && c <= 'Z') {
            return c + 32;
        }
        return c;
    }

    bool mengandung(const char str[], const char sub[]) {
        int lenStr = panjangString(str);
        int lenSub = panjangString(sub);
        if (lenSub > lenStr) return false;
        for (int i = 0; i <= lenStr - lenSub; i++) {
            bool cocok = true;
            for (int j = 0; j < lenSub; j++) {
                if (kecilkan(str[i + j]) != kecilkan(sub[j])) {
                    cocok = false;
                    break;
                }
            }
            if (cocok) return true;
        }
        return false;
    }

    bool adalahDigit(char c) {
        return c >= '0' && c <= '9';
    }

    void tampilkanGaris(char karakter, int panjang) {
        for (int i = 0; i < panjang; i++) {
            cout << karakter;
        }
        cout << endl;
    }

    void tampilkanHeader() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "          *** TASKKU - Manajemen Tugas ***" << endl;
        cout << "          Aplikasi Tugas Harian Mahasiswa" << endl;
        tampilkanGaris('=', 55);
        cout << endl;
    }

public:
    TaskKu() {
        jumlahTugas = 0;
    }

    bool login() {
        char inputNama[MAX_CHAR];
        char inputNIM[MAX_CHAR];
        int percobaan = 0;
        int maxPercobaan = 3;

        tampilkanHeader();
        cout << "  Silakan login untuk melanjutkan." << endl;
        tampilkanGaris('-', 55);
        cout << endl;

        while (percobaan < maxPercobaan) {
            cout << "  Nama (Username)  : ";
            cin.getline(inputNama, MAX_CHAR);
            cout << "  NIM  (Password)  : ";
            cin.getline(inputNIM, MAX_CHAR);
            cout << endl;

            if (panjangString(inputNama) == 0 || panjangString(inputNIM) == 0) {
                cout << "  [!] Nama dan NIM tidak boleh kosong!" << endl;
                percobaan++;
                cout << "  Sisa percobaan: " << (maxPercobaan - percobaan) << endl;
                tampilkanGaris('-', 55);
                continue;
            }

            bool nimValid = true;
            for (int i = 0; i < panjangString(inputNIM); i++) {
                if (!adalahDigit(inputNIM[i])) {
                    nimValid = false;
                    break;
                }
            }

            if (!nimValid) {
                cout << "  [!] NIM harus berisi angka saja!" << endl;
                percobaan++;
                cout << "  Sisa percobaan: " << (maxPercobaan - percobaan) << endl;
                tampilkanGaris('-', 55);
                continue;
            }

            salinString(userAktif.nama, inputNama);
            salinString(userAktif.nim, inputNIM);
            cout << "  [v] Login berhasil! Selamat datang, " << userAktif.nama << "!" << endl;
            cout << endl;
            return true;
        }

        cout << "  [x] Login gagal! Percobaan habis." << endl;
        return false;
    }

    void tampilkanMenu() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "  MENU UTAMA - TASKKU" << endl;
        cout << "  User: " << userAktif.nama << " | NIM: " << userAktif.nim << endl;
        tampilkanGaris('=', 55);
        cout << "  [1] Tambah Tugas Baru" << endl;
        cout << "  [2] Hapus Tugas" << endl;
        cout << "  [3] Lihat Daftar Tugas Aktif (Belum Selesai)" << endl;
        cout << "  [4] Tandai Tugas Selesai" << endl;
        cout << "  [5] Lihat Riwayat Tugas Selesai" << endl;
        cout << "  [6] Statistik Tugas (Iteratif & Rekursif)" << endl;
        cout << "  [7] Cari Tugas (Rekursif)" << endl;
        cout << "  [8] Simpan Semua Tugas ke File (.txt)" << endl;
        cout << "  [0] Logout & Keluar" << endl;
        tampilkanGaris('-', 55);
        cout << "  Pilihan Anda: ";
    }

    void tambahTugas() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "          TAMBAH TUGAS BARU" << endl;
        tampilkanGaris('=', 55);

        if (jumlahTugas >= MAX_TUGAS) {
            cout << "  [!] Daftar tugas sudah penuh!" << endl;
            return;
        }

        char nama[MAX_CHAR], matkul[MAX_CHAR], deadline[MAX_CHAR];

        cout << endl;
        cout << "  Nama Tugas   : ";
        cin.getline(nama, MAX_CHAR);
        cout << "  Mata Kuliah  : ";
        cin.getline(matkul, MAX_CHAR);
        cout << "  Deadline     : ";
        cin.getline(deadline, MAX_CHAR);

        if (panjangString(nama) == 0 || panjangString(matkul) == 0 || panjangString(deadline) == 0) {
            cout << endl;
            cout << "  [!] Semua field harus diisi!" << endl;
            return;
        }

        salinString(daftarTugas[jumlahTugas].namaTugas, nama);
        salinString(daftarTugas[jumlahTugas].mataKuliah, matkul);
        salinString(daftarTugas[jumlahTugas].deadline, deadline);
        daftarTugas[jumlahTugas].selesai = false;
        jumlahTugas++;

        cout << endl;
        cout << "  [v] Tugas berhasil ditambahkan!" << endl;
        cout << "  Total tugas saat ini: " << jumlahTugas << endl;
    }

    void hapusTugas() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "          HAPUS TUGAS" << endl;
        tampilkanGaris('=', 55);

        if (jumlahTugas == 0) {
            cout << "  [!] Belum ada tugas yang tersimpan." << endl;
            return;
        }

        cout << endl;
        cout << "  Daftar Semua Tugas:" << endl;
        tampilkanGaris('-', 55);

        for (int i = 0; i < jumlahTugas; i++) {
            cout << "  [" << (i + 1) << "] " << daftarTugas[i].namaTugas
                 << " | " << daftarTugas[i].mataKuliah
                 << " | " << daftarTugas[i].deadline;
            if (daftarTugas[i].selesai) {
                cout << " (SELESAI)";
            }
            cout << endl;
        }

        tampilkanGaris('-', 55);
        cout << "  Masukkan nomor tugas yang ingin dihapus (0 = batal): ";
        int pilihan;
        cin >> pilihan;
        cin.ignore();

        if (pilihan < 1 || pilihan > jumlahTugas) {
            cout << "  [!] Batal atau nomor tidak valid." << endl;
            return;
        }

        char namaHapus[MAX_CHAR];
        salinString(namaHapus, daftarTugas[pilihan - 1].namaTugas);

        for (int i = pilihan - 1; i < jumlahTugas - 1; i++) {
            daftarTugas[i] = daftarTugas[i + 1];
        }
        jumlahTugas--;

        cout << endl;
        cout << "  [v] Tugas \"" << namaHapus << "\" berhasil dihapus!" << endl;
        cout << "  Total tugas tersisa: " << jumlahTugas << endl;
    }

    int hitungTugasAktifIteratif() {
        int count = 0;
        for (int i = 0; i < jumlahTugas; i++) {
            if (!daftarTugas[i].selesai) {
                count++;
            }
        }
        return count;
    }

    int hitungTugasAktifRekursif(int index) {
        if (index >= jumlahTugas) {
            return 0;
        }
        if (!daftarTugas[index].selesai) {
            return 1 + hitungTugasAktifRekursif(index + 1);
        } else {
            return hitungTugasAktifRekursif(index + 1);
        }
    }

    int hitungTugasSelesaiIteratif() {
        int count = 0;
        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai) {
                count++;
            }
        }
        return count;
    }

    int hitungTugasSelesaiRekursif(int index) {
        if (index >= jumlahTugas) {
            return 0;
        }
        if (daftarTugas[index].selesai) {
            return 1 + hitungTugasSelesaiRekursif(index + 1);
        } else {
            return hitungTugasSelesaiRekursif(index + 1);
        }
    }

    void tampilkanTugasRekursif(int index, int nomor, bool tampilkanAktif) {
        if (index >= jumlahTugas) {
            return;
        }
        if (tampilkanAktif && !daftarTugas[index].selesai) {
            cout << "  " << nomor << ".   "
                 << daftarTugas[index].namaTugas << "\t\t"
                 << daftarTugas[index].mataKuliah << "\t\t"
                 << daftarTugas[index].deadline << endl;
            tampilkanTugasRekursif(index + 1, nomor + 1, tampilkanAktif);
        } else if (!tampilkanAktif && daftarTugas[index].selesai) {
            cout << "  " << nomor << ".   "
                 << daftarTugas[index].namaTugas << "\t\t"
                 << daftarTugas[index].mataKuliah << "\t\t"
                 << daftarTugas[index].deadline << endl;
            tampilkanTugasRekursif(index + 1, nomor + 1, tampilkanAktif);
        } else {
            tampilkanTugasRekursif(index + 1, nomor, tampilkanAktif);
        }
    }

    int cariTugasRekursif(const char keyword[], int index) {
        if (index >= jumlahTugas) {
            return 0;
        }

        int ditemukan = 0;

        if (mengandung(daftarTugas[index].namaTugas, keyword) ||
            mengandung(daftarTugas[index].mataKuliah, keyword)) {
            cout << "  >> " << daftarTugas[index].namaTugas
                 << " | " << daftarTugas[index].mataKuliah
                 << " | " << daftarTugas[index].deadline;
            if (daftarTugas[index].selesai) {
                cout << " [SELESAI]";
            } else {
                cout << " [AKTIF]";
            }
            cout << endl;
            ditemukan = 1;
        }

        return ditemukan + cariTugasRekursif(keyword, index + 1);
    }

    void tampilkanTugasAktif() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "     DAFTAR TUGAS AKTIF (Belum Diselesaikan)" << endl;
        tampilkanGaris('=', 55);

        int aktif = hitungTugasAktifIteratif();

        if (aktif == 0) {
            cout << endl;
            cout << "  [i] Tidak ada tugas aktif. Semua sudah selesai!" << endl;
            return;
        }

        cout << endl;
        cout << "  No   Nama Tugas          Mata Kuliah       Deadline" << endl;
        tampilkanGaris('-', 55);

        tampilkanTugasRekursif(0, 1, true);

        tampilkanGaris('-', 55);
        cout << "  Total tugas aktif: " << aktif << endl;
    }

    void tandaiSelesai() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "          TANDAI TUGAS SELESAI" << endl;
        tampilkanGaris('=', 55);

        int aktif = hitungTugasAktifIteratif();

        if (aktif == 0) {
            cout << endl;
            cout << "  [i] Tidak ada tugas aktif untuk ditandai." << endl;
            return;
        }

        cout << endl;
        cout << "  Tugas yang belum selesai:" << endl;
        tampilkanGaris('-', 55);

        int mapping[MAX_TUGAS];
        int count = 0;
        for (int i = 0; i < jumlahTugas; i++) {
            if (!daftarTugas[i].selesai) {
                count++;
                mapping[count] = i;
                cout << "  [" << count << "] " << daftarTugas[i].namaTugas
                     << " | " << daftarTugas[i].mataKuliah
                     << " | " << daftarTugas[i].deadline << endl;
            }
        }

        tampilkanGaris('-', 55);
        cout << "  Masukkan nomor tugas yang selesai (0 = batal): ";
        int pilihan;
        cin >> pilihan;
        cin.ignore();

        if (pilihan < 1 || pilihan > count) {
            cout << "  [!] Batal atau nomor tidak valid." << endl;
            return;
        }

        int indexAsli = mapping[pilihan];
        daftarTugas[indexAsli].selesai = true;

        cout << endl;
        cout << "  [v] Tugas \"" << daftarTugas[indexAsli].namaTugas
             << "\" berhasil ditandai selesai!" << endl;
    }

    void tampilkanRiwayat() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "     RIWAYAT TUGAS YANG SUDAH SELESAI" << endl;
        tampilkanGaris('=', 55);

        int selesai = hitungTugasSelesaiIteratif();

        if (selesai == 0) {
            cout << endl;
            cout << "  [i] Belum ada tugas yang selesai." << endl;
            return;
        }

        cout << endl;
        cout << "  No   Nama Tugas          Mata Kuliah       Deadline" << endl;
        tampilkanGaris('-', 55);

        tampilkanTugasRekursif(0, 1, false);

        tampilkanGaris('-', 55);
        cout << "  Total tugas selesai: " << selesai << endl;
    }

    void tampilkanStatistik() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "     STATISTIK TUGAS (Iteratif & Rekursif)" << endl;
        tampilkanGaris('=', 55);
        cout << endl;

        int aktifIteratif = hitungTugasAktifIteratif();
        int selesaiIteratif = hitungTugasSelesaiIteratif();

        int aktifRekursif = hitungTugasAktifRekursif(0);
        int selesaiRekursif = hitungTugasSelesaiRekursif(0);

        cout << "  === Hasil Perhitungan ITERATIF ===" << endl;
        cout << "  Tugas Aktif    : " << aktifIteratif << endl;
        cout << "  Tugas Selesai  : " << selesaiIteratif << endl;
        cout << "  Total Tugas    : " << jumlahTugas << endl;
        cout << endl;

        cout << "  === Hasil Perhitungan REKURSIF ===" << endl;
        cout << "  Tugas Aktif    : " << aktifRekursif << endl;
        cout << "  Tugas Selesai  : " << selesaiRekursif << endl;
        cout << "  Total Tugas    : " << jumlahTugas << endl;
        cout << endl;

        tampilkanGaris('-', 55);

        if (jumlahTugas > 0) {
            int persentase = (selesaiIteratif * 100) / jumlahTugas;
            cout << "  Progres Penyelesaian: " << persentase << "%" << endl;

            if (persentase == 100) {
                cout << "  >> Luar biasa! Semua tugas sudah selesai! <<" << endl;
            } else if (persentase >= 75) {
                cout << "  >> Hebat! Tinggal sedikit lagi! <<" << endl;
            } else if (persentase >= 50) {
                cout << "  >> Sudah setengah jalan, semangat! <<" << endl;
            } else if (persentase > 0) {
                cout << "  >> Ayo mulai kerjakan tugasmu! <<" << endl;
            } else {
                cout << "  >> Belum ada tugas yang selesai, ayo mulai! <<" << endl;
            }
        } else {
            cout << "  [i] Belum ada tugas yang terdaftar." << endl;
        }
    }

    void cariTugas() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "     CARI TUGAS (Metode Rekursif)" << endl;
        tampilkanGaris('=', 55);

        if (jumlahTugas == 0) {
            cout << endl;
            cout << "  [i] Belum ada tugas yang terdaftar." << endl;
            return;
        }

        char keyword[MAX_CHAR];
        cout << endl;
        cout << "  Masukkan kata kunci pencarian: ";
        cin.getline(keyword, MAX_CHAR);

        if (panjangString(keyword) == 0) {
            cout << "  [!] Kata kunci tidak boleh kosong!" << endl;
            return;
        }

        cout << endl;
        cout << "  Hasil pencarian untuk \"" << keyword << "\":" << endl;
        tampilkanGaris('-', 55);

        int ditemukan = cariTugasRekursif(keyword, 0);

        tampilkanGaris('-', 55);

        if (ditemukan == 0) {
            cout << "  [i] Tidak ditemukan tugas dengan kata kunci tersebut." << endl;
        } else {
            cout << "  Total ditemukan: " << ditemukan << " tugas." << endl;
        }
    }

    void simpanKeFile() {
        cout << endl;
        tampilkanGaris('=', 55);
        cout << "     SIMPAN TUGAS KE FILE (.txt)" << endl;
        tampilkanGaris('=', 55);

        if (jumlahTugas == 0) {
            cout << endl;
            cout << "  [!] Belum ada tugas untuk disimpan." << endl;
            return;
        }

        char namaFile[100] = "TASKKU_";
        int pos = panjangString(namaFile);
        for (int i = 0; userAktif.nim[i] != '\0'; i++) {
            namaFile[pos++] = userAktif.nim[i];
        }
        namaFile[pos++] = '.';
        namaFile[pos++] = 't';
        namaFile[pos++] = 'x';
        namaFile[pos++] = 't';
        namaFile[pos] = '\0';

        FILE* file = fopen(namaFile, "w");

        if (file == NULL) {
            cout << "  [!] Gagal membuat file!" << endl;
            return;
        }

        fprintf(file, "========================================================\n");
        fprintf(file, "     ARSIP TUGAS - TASKKU\n");
        fprintf(file, "========================================================\n");
        fprintf(file, "  Nama : %s\n", userAktif.nama);
        fprintf(file, "  NIM  : %s\n", userAktif.nim);
        fprintf(file, "========================================================\n\n");

        fprintf(file, "--- TUGAS AKTIF (Belum Selesai) ---\n");
        int noAktif = 0;
        for (int i = 0; i < jumlahTugas; i++) {
            if (!daftarTugas[i].selesai) {
                noAktif++;
                fprintf(file, "  %d. %s | %s | Deadline: %s\n",
                        noAktif, daftarTugas[i].namaTugas,
                        daftarTugas[i].mataKuliah,
                        daftarTugas[i].deadline);
            }
        }
        if (noAktif == 0) {
            fprintf(file, "  (Tidak ada tugas aktif)\n");
        }
        fprintf(file, "\n");

        fprintf(file, "--- TUGAS SELESAI ---\n");
        int noSelesai = 0;
        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai) {
                noSelesai++;
                fprintf(file, "  %d. %s | %s | Deadline: %s\n",
                        noSelesai, daftarTugas[i].namaTugas,
                        daftarTugas[i].mataKuliah,
                        daftarTugas[i].deadline);
            }
        }
        if (noSelesai == 0) {
            fprintf(file, "  (Tidak ada tugas selesai)\n");
        }

        fprintf(file, "\n========================================================\n");
        fprintf(file, "  Total Tugas Aktif  : %d\n", noAktif);
        fprintf(file, "  Total Tugas Selesai: %d\n", noSelesai);
        fprintf(file, "  Total Semua Tugas  : %d\n", jumlahTugas);
        fprintf(file, "========================================================\n");

        fclose(file);

        cout << endl;
        cout << "  [v] Berhasil menyimpan ke file: " << namaFile << endl;
        cout << "  Total " << jumlahTugas << " tugas telah diarsipkan." << endl;
    }

    void jalankan() {
        if (!login()) {
            cout << endl;
            cout << "  Program dihentikan. Sampai jumpa!" << endl;
            return;
        }

        int pilihan;

        do {
            tampilkanMenu();
            cin >> pilihan;
            cin.ignore();

            switch (pilihan) {
                case 1:
                    tambahTugas();
                    break;
                case 2:
                    hapusTugas();
                    break;
                case 3:
                    tampilkanTugasAktif();
                    break;
                case 4:
                    tandaiSelesai();
                    break;
                case 5:
                    tampilkanRiwayat();
                    break;
                case 6:
                    tampilkanStatistik();
                    break;
                case 7:
                    cariTugas();
                    break;
                case 8:
                    simpanKeFile();
                    break;
                case 0:
                    cout << endl;
                    tampilkanGaris('=', 55);
                    cout << "  Terima kasih telah menggunakan TASKKU!" << endl;
                    cout << "  Sampai jumpa, " << userAktif.nama << "!" << endl;
                    tampilkanGaris('=', 55);
                    cout << endl;
                    break;
                default:
                    cout << endl;
                    cout << "  [!] Pilihan tidak valid! Silakan pilih 0-8." << endl;
                    break;
            }

            if (pilihan != 0) {
                cout << endl;
                cout << "  Tekan Enter untuk kembali ke menu...";
                cin.get();
            }

        } while (pilihan != 0);
    }
};

int main() {
    TaskKu app;
    app.jalankan();
    return 0;
}
