#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdlib.h>

// Variabel GLobal
#define MaksData 999

typedef struct {
    int Major;
    int Minor;
    int Patch;
    char Status[10];
} Ver;

typedef struct {
    int Hari;
    int Bulan;
    int Tahun;
} Time;

typedef struct {
    char ID[5];
    char Nama[51];
    char Telp[14];
    char Layanan[13];
    float Berat;
    float Biaya;
    Time Waktu;
} Data_Transaksi;

// MODUL PROCEDURE
    // Level 1
    void Baca_Riwayat_Data (Ver *VActual, Ver *V, Data_Transaksi T[], int *n, int *valid);
    void Tampilkan_Menu (int *KondisiMemori);
    void Input_Data (Data_Transaksi T[], int *n, int *batal);
    void Simpan_Data (Data_Transaksi T[], int *n, int *status);
    void Menu_Cetak_Data (Data_Transaksi T[], int *n);
    void Menu_InfoApp (Ver *VActual);
    void Tampilkan_Tanggal(void);

    // Level 2
    void Buat_File_data_laundry (Ver *VActual);
    void Tampilkan_JenisLayanan_Dan_Harga (float Berat);
    void Bikin_ID (char *id_hasil, int *n);
    void Opsi_Data_Yang_Akan_Ditampilkan (void);
    void Tampilkan_Semua (Data_Transaksi T[], int n);
    void Tampilkan_Per_Layanan (Data_Transaksi T[], int n);
    void Tampilkan_Rekap (Data_Transaksi T[], int n);
    void Tampilkan_Laporan_Laba (Data_Transaksi T[], int n);

    // Level 3
    void Tampilkan_Jenis_Layanan (void);                        // Ada di bawah Modul Prosedur Tampilkan_Per_Layanan

// MODUL FUNCTION
    // Level 1

    // Level 2
    int Cek_Input_Ganda (Data_Transaksi T[], int n, Data_Transaksi Baru); // Ada di bawah Modul Prosedur Input_Data

    // Level 3
    float Biaya (int Jenis_layanan, float Berat);               // Ada di bawah Modul Prosedur Input_Data dan Prosedur Tampilkan_JenisLayanan_Dan_Harga
    float SUM_data (Data_Transaksi T[], int n, int tipe);       // Ada di bawah Modul Prosedur Tampilkan_Rekap
    int Jumlah_Diskon (Data_Transaksi T[], int n);              // Ada di bawah Modul Prosedur Tampilkan_Rekap
    Time Ambil_Waktu (void);

    //Belum Diposisikan
    float Biaya_Operasional_Per_Kg (char Layanan[], float Berat);


// PROGRAM UTAMA
int main(){
    Ver AppVersion = {1, 0, 0, "Beta"};
    Ver DataVersion = {0};
    
    Data_Transaksi Data[MaksData];
    int Jumlah_Riwayat = 0;
    int pilihan = 0;
    int status = 1;
    int batal = 0;
    int MemoriPenuh;

    Baca_Riwayat_Data (&AppVersion, &DataVersion, Data, &Jumlah_Riwayat, &status);

    if (status) {
        for (pilihan = 0; pilihan != 4;) {
            if (Jumlah_Riwayat < MaksData) {
                MemoriPenuh = 0;
            } else {
                MemoriPenuh = 1;
            }
            
            Tampilkan_Menu(&MemoriPenuh);
            Tampilkan_Tanggal();
            printf ("Pilihan menu : ");
            if (scanf ("%d", &pilihan) != 1) {
            pilihan = 0;
            }
            while (getchar() != '\n');
            system("cls");

            if (pilihan == 1) {
                if (!MemoriPenuh) {
                    batal = 0;
                    Input_Data (Data, &Jumlah_Riwayat, &batal);
                    if (!batal) {
                        Simpan_Data (Data, &Jumlah_Riwayat, &status);
                        if (status == 0) {
                            printf ("error: Gagal menyimpan data ke file data_laundry.txt\n");
                            status = 1;
                        }
                    }
                } else {
                    printf ("Maaf, data_laundry.txt mencapai batas maksimal\n");
                }
            } else if (pilihan == 2) {
                Menu_Cetak_Data (Data, &Jumlah_Riwayat);
            } else if (pilihan == 3) {
                Menu_InfoApp (&AppVersion);
            } else if (pilihan != 4) {
                printf ("Mohon pilih opsi yang tersedia!\n");
            }

            if (pilihan != 4){
                printf ("Tekan enter untuk kembali ke opsi menu utama\n");
                while (getchar() != '\n');
                system("cls");
            }
        }
    } else if (!status) {
        printf ("Maaf, aplikasi mengalami kendala\n");
        printf ("tekan enter untuk keluar\n");
        while (getchar() != '\n');
        system("cls");
        return 1;
    }

    return 0;
}

// BODY MODUL PROCEDURE
void Baca_Riwayat_Data (Ver *VActual, Ver *V, Data_Transaksi T[], int *n, int *valid) {
    Data_Transaksi temp;
    FILE *file;
    int PemeriksaanScanFile = 0;

    *n = 0;
    *valid = 1;

    file = fopen ("data_laundry.txt", "r");
    if (file == NULL) {
        printf ("File data_laundry.txt belum ada, membuat file baru...\n");
        Buat_File_data_laundry (VActual);
    } else {
        fscanf (file, "Version : %d.%d.%d.%9[^\n]", &(*V).Major, &(*V).Minor, &(*V).Patch, (*V).Status);
        while ((*n < MaksData) && (PemeriksaanScanFile = fscanf (file, " %4[^|] | %50[^|] | %13[^|] | %12[^|] | %f | %f | %d-%d-%d\n", temp.ID, temp.Nama, temp.Telp, temp.Layanan, 
                        &temp.Berat, &temp.Biaya, 
                        &temp.Waktu.Hari, &temp.Waktu.Bulan, &temp.Waktu.Tahun)) == 9) {
            T[*n] = temp;
            (*n)++;
        }

        if (PemeriksaanScanFile != 9 && PemeriksaanScanFile != EOF) {
            *valid = 0;
            printf ("Peringatan: Format data pada file rusak atau tidak sesuai pada transaksi ke-%d!\n", *n + 1);
        } else if (*n >= MaksData) {
            int check;

            while ((check = fgetc(file)) != EOF && isspace(check));
            if (check != EOF) {
                printf("Peringatan: Kapasitas memori penuh, sebagian data di file tidak dimuat.\n");
            }
        }
        
        fclose (file);
    }
}

void Tampilkan_Menu(int *KondisiMemori){
    printf("=== MENU APLIKASI LAUNDRY ===\n");
    printf("1. Input Transaksi %s\n", (*KondisiMemori) ? "(Maaf, kapasitas data_laundry.txt sudah penuh)" : "");
    printf("2. Cetak Data Laundry\n");
    printf("3. About\n");
    printf("4. Keluar\n");
}

void Input_Data (Data_Transaksi T[], int *n, int *batal) {
    Data_Transaksi temp = {0};
    int Layanan;
    int Valid;
    char Validasi = 0;

    while (Validasi != 'Y' && Validasi != 'C') {
        Valid = 0;
        Validasi = 0;
        temp.Nama[0] = 0;
        printf ("Input...\n");

        while (temp.Nama[0] == 0) {
            printf ("Nama Pelanggan     : ");
            scanf ("%50[^\n]", temp.Nama);
            while (getchar() != '\n');

            if (temp.Nama[0] == 0) {
                printf ("Nama harus diisi!\n");
            }
        }

        printf ("No. Telepon        : ");
        scanf ("%13[^\n]", temp.Telp);
        while (getchar() != '\n');
        if (temp.Telp[0] == 0) {
            temp.Telp[0] = '-';
        }

        temp.Berat = 0;
        while (temp.Berat <= 0) {
            printf ("Berat Laundry (kg) : ");
            scanf (" %f", &temp.Berat);
            while (getchar() != '\n');
            
            if (temp.Berat <= 0) {
                printf ("Berat harus lebih berat dari 0!\n");
            }
        }

        while (!Valid) {
            Valid = 0;
            Tampilkan_JenisLayanan_Dan_Harga (temp.Berat);
            printf ("Pilihan : ");
            scanf (" %d", &Layanan);
            while (getchar() != '\n');

            if (Layanan >= 1 && Layanan <= 3) {
                switch (Layanan) {
                    case 1:
                        strcpy (temp.Layanan, "Cuci Kering");
                        break;
                    case 2:
                        strcpy (temp.Layanan, "Cuci Setrika");
                        break;
                    case 3:
                        strcpy (temp.Layanan, "Express");
                        break;
                }
                temp.Biaya = Biaya (Layanan, temp.Berat);
                Valid = 1;
            } else {
                printf ("Layanan tidak tersedia, mohon pilih layanan yang tersedia\n");
            }
        }
        printf ("Total Biaya       : %.0f\n", temp.Biaya);

        Bikin_ID (temp.ID, n);
        temp.Waktu = Ambil_Waktu ();
        printf ("ID Transaksi      : %s\n", temp.ID);
        printf ("Tanggal           : %02d-%02d-%04d\n",temp.Waktu.Hari, temp.Waktu.Bulan, temp.Waktu.Tahun);

        if (Cek_Input_Ganda (T, *n, temp) == 1) {
            printf ("Peringatan: transaksi yang sama sudah diinput hari ini!\n");
        }

        while (Validasi != 'Y' && Validasi != 'N' && Validasi != 'C') {
            printf ("Simpan transaksi ini? Y/N/C : ");
            scanf (" %c", &Validasi);
            while (getchar() != '\n');

            if (Validasi != 'Y' && Validasi != 'N' && Validasi != 'C') {
                printf ("Hanya menerima jawaban Y (Yes), N (No), atau C (Cancle)\n");
            }
        }
    }

    if (Validasi == 'Y') {
        T[*n] = temp;
        (*n)++;
    } else if (Validasi == 'C') {
        *batal = 1;
    }
}

void Simpan_Data (Data_Transaksi T[], int *n, int *status) {
    FILE *file;
    file = fopen ("data_laundry.txt", "a");
    if (file == NULL) {
        printf ("error: Gagal membuka file data_laundry.txt\n");
        *status = 0;
    } else {
        fprintf (file, "%s|%s|%s|%s|%.3f|%.0f|%02d-%02d-%04d\n", T[*n - 1].ID, T[*n - 1].Nama, T[*n - 1].Telp, T[*n - 1].Layanan, 
                T[*n - 1].Berat, T[*n - 1].Biaya, 
                T[*n - 1].Waktu.Hari, T[*n - 1].Waktu.Bulan, T[*n - 1].Waktu.Tahun);
        fclose(file);
        *status = 1;
    }
}

void Menu_Cetak_Data (Data_Transaksi T[], int *n){
    int Opsi = 0;
    if (!(*n)) {
        printf ("Belum ada transaksi\n");
    } else {
         while (Opsi != 5) {
            Opsi_Data_Yang_Akan_Ditampilkan ();
            printf ("Pilihan : ");
            scanf (" %d", &Opsi);
            while (getchar() != '\n');

            if (Opsi == 1){
                Tampilkan_Semua(T, *n);
            } else if (Opsi == 2){
                Tampilkan_Per_Layanan(T, *n);
            } else if (Opsi == 3){
                Tampilkan_Rekap(T, *n);
            } else if (Opsi == 4){
                Tampilkan_Laporan_Laba(T, *n);
            } else if (Opsi != 5){
                printf ("Opsi tersebut tidak tersedia\n");
            }
        }
    }
}

void Menu_InfoApp (Ver *VActual) {
    printf ("\n");
    printf ("=== Tentang Aplikasi ===\n");
    printf ("Program Kasir Laundry v%d.%d.%d (%s)\n", (*VActual).Major, (*VActual).Minor, (*VActual).Patch, (*VActual).Status);
    printf ("Developer :\n");
    printf ("1. Adika Ramadhan Putra\n");
    printf ("2. Fairuz Khalil Azmi\n");
    printf ("3. Naufal Luthfi Abdillah\n");
    printf ("© 2026 - Kelompok aKU TeRBaIK oRAnG dIDuNIa\n\n");
}

void Buat_File_data_laundry (Ver *VActual) {
    FILE *file;
    file = fopen ("data_laundry.txt", "w");

    if (file == NULL) {
        printf("error: Gagal membuat file data_laundry\n");
    } else {
        fprintf (file, "Version : %d.%d.%d.%s\n", (*VActual).Major, (*VActual).Minor, (*VActual).Patch, (*VActual).Status);
        fclose(file);
    }
}


void Opsi_Data_Yang_Akan_Ditampilkan (void){
    printf ("=== CETAK DATA LAUNDRY ===\n");
    printf ("1. Tampilkan Semua Transaksi\n");
    printf ("2. Tampilkan Transaksi per Jenis Layanan\n");
    printf ("3. Tampilkan Rekapitulasi\n");
    printf ("4. Laporan Laba Bersih\n");
    printf ("5. Kembali ke Menu Utama\n");
}

void Tampilkan_JenisLayanan_Dan_Harga (float Berat) {
    printf ("Pilih Jenis Layanan...\n");
    printf ("1. Cuci Kering  : Rp %.0f\n", Biaya (1, Berat));
    printf ("2. Cuci Setrika : Rp %.0f\n", Biaya (2, Berat));
    printf ("3. Express      : Rp %.0f\n", Biaya (3, Berat));
}

void Tampilkan_Semua (Data_Transaksi T[], int n){
    int i;
    printf ("=======================================================================================================================\n");
    printf ("                                                  LAPORAN LAUNDRY\n");
    printf ("=======================================================================================================================\n");
    printf ("%-5s %-50s %-14s %-13s %8s %12s  %-10s\n",
            "ID", "Nama", "Nomor Telepon", "Layanan", "Berat", "Biaya", "Tanggal");
    printf ("-----------------------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf ("%-5s %-50.50s %-14s %-13s %5.1f kg Rp %9.0f  %02d-%02d-%04d\n",
                T[i].ID, T[i].Nama, T[i].Telp, T[i].Layanan,
                T[i].Berat, T[i].Biaya, T[i].Waktu.Hari, T[i].Waktu.Bulan, T[i].Waktu.Tahun);
    }

    printf ("-----------------------------------------------------------------------------------------------------------------------\n");

    printf ("Tekan enter untuk kembali\n");
    while (getchar() != '\n');
}

void Tampilkan_Per_Layanan (Data_Transaksi T[], int n){
    int Layanan = 0;
    int i;
    int Jumlah_Ditemukan = 0;
    char Nama_Layanan[13];

    while (Layanan < 1 || Layanan > 3) {
        Tampilkan_Jenis_Layanan ();
        printf ("Pilihan : ");
        scanf (" %d", &Layanan);
        while (getchar() != '\n');

        if (Layanan < 1 || Layanan > 3) {
            printf ("Layanan tidak tersedia, mohon pilih layanan yang tersedia\n");
        }
    }

    switch (Layanan) {
        case 1:
            strcpy (Nama_Layanan, "Cuci Kering");
            break;
        case 2:
            strcpy (Nama_Layanan, "Cuci Setrika");
            break;
        case 3:
            strcpy (Nama_Layanan, "Express");
            break;
    }

    printf ("=======================================================================================================================\n");
    printf ("                                        TRANSAKSI LAYANAN %s\n", Nama_Layanan);
    printf ("=======================================================================================================================\n");
    printf ("%-5s %-50s %-14s %-13s %8s %12s  %-10s\n",
            "ID", "Nama", "Nomor Telepon", "Layanan", "Berat", "Biaya", "Tanggal");
    printf ("-----------------------------------------------------------------------------------------------------------------------\n");

    // Tampilkan hanya transaksi yang layanannya cocok
    for (i = 0; i < n; i++) {
        if (strcmp (T[i].Layanan, Nama_Layanan) == 0) {
            printf ("%-5s %-50.50s %-14s %-13s %5.1f kg Rp %9.0f  %02d-%02d-%04d\n",
                    T[i].ID, T[i].Nama, T[i].Telp, T[i].Layanan,
                    T[i].Berat, T[i].Biaya,
                    T[i].Waktu.Hari, T[i].Waktu.Bulan, T[i].Waktu.Tahun);
            Jumlah_Ditemukan++;
        }
    }

    if (Jumlah_Ditemukan == 0) {
        printf ("Belum ada transaksi untuk layanan %s\n", Nama_Layanan);
    }
    printf ("-----------------------------------------------------------------------------------------------------------------------\n");
    printf ("Jumlah transaksi %s = %d\n", Nama_Layanan, Jumlah_Ditemukan);
}

void Tampilkan_Rekap (Data_Transaksi T[], int n){
    printf ("=== REKAPITULASI ===\n");
    printf ("Jumlah Transaksi   : %d\n", n);
    printf ("Total Berat Cucian : %.2f kg\n", SUM_data (T, n, 1));
    printf ("Transaksi Diskon   : %d Pelanggan\n", Jumlah_Diskon (T, n));
    printf ("Total Pendapatan   : Rp %.0f\n", SUM_data (T, n, 2));
    
    printf ("Tekan enter untuk kembali\n");
    while (getchar() != '\n');
}

void Tampilkan_Jenis_Layanan () {
    printf ("==============================================\n");
    printf ("    Pilih Jenis Layanan Yang Ingin Dicetak\n");
    printf ("==============================================\n");
    printf (" 1. Cuci Kering\n");
    printf (" 2. Cuci Setrika\n");
    printf (" 3. Express\n");
    printf ("----------------------------------------------\n");
}

void Tampilkan_Laporan_Laba (Data_Transaksi T[], int n){
    int i;
    float Operasional;
    float Laba;
    float Total_Pendapatan = 0;
    float Total_Operasional = 0;
    float Total_Laba = 0;
    
    for (i = 0; i < n; i++) {
        Operasional = Biaya_Operasional_Per_Kg (T[i].Layanan, T[i].Berat);
        Laba = T[i].Biaya - Operasional;
        Total_Pendapatan  += T[i].Biaya;
        Total_Operasional += Operasional;
        Total_Laba        += Laba;
    }
    
    printf ("================================================================\n");
    printf ("                   LAPORAN LABA BERSIH\n");
    printf ("===============================================================\n");
    printf (    "Total Pendapatan   : Rp %.0f\n", Total_Pendapatan);
    printf (    "Total Operasional  : Rp %.0f\n", Total_Operasional);
    printf (    "Laba Bersih        : Rp %.0f\n", Total_Laba);
    printf ("---------------------------------------------------------------\n");
    printf ("tekan enter untuk kembali\n");
    while (getchar() != '\n');
}

void Tampilkan_Tanggal (void){
    Time t = Ambil_Waktu();
    printf("Tanggal: %02d-%02d-%04d\n", t.Hari, t.Bulan, t.Tahun);
}

// BODY MODUL FUNCTION

Time Ambil_Waktu (void) {
    Time Hasil;
    time_t detikMentah;
    struct tm WaktuSekarang;

    detikMentah = time(NULL);
    WaktuSekarang = *localtime(&detikMentah);
    Hasil.Hari  = WaktuSekarang.tm_mday;
    Hasil.Bulan = WaktuSekarang.tm_mon + 1;
    Hasil.Tahun = WaktuSekarang.tm_year + 1900;

    return Hasil;
}

float Biaya (int Jenis_layanan, float Berat) {
    int Tarif = 0;
    float Hasil;
    switch (Jenis_layanan) {
        case 1:
            Tarif = 5000;
            break;
        case 2:
            Tarif = 7000;
            break;
        case 3:
            Tarif = 10000;
            break;
    }

    Hasil = Berat * Tarif;

    if (Berat > 5) {
        Hasil -= (Hasil * 10)/100;
    }

    return Hasil;
}

void Bikin_ID (char *id_hasil, int *n) {
    sprintf(id_hasil, "L%03d", *n + 1);
}

float SUM_data (Data_Transaksi T[], int n, int tipe) {
    float Hasil = 0;

    for (int i = 0; i < n; i++) {
        switch (tipe) {
            case 1:
                Hasil += T[i].Berat;
                break;
            case 2:
                Hasil += T[i].Biaya;
                break;
        }
    }

    return Hasil;
}

int Jumlah_Diskon (Data_Transaksi T[], int n) {
    int Hasil = 0;
    for (int i = 0; i < n; i++) {
        if (T[i].Berat > 5) {
            Hasil += 1;
        }
    }
    return Hasil;
}

int Cek_Input_Ganda (Data_Transaksi T[], int n, Data_Transaksi Baru){
    int i;
    int hasil = 0;
    float selisih;

    for(i = 0; i < n; i++){
        selisih = T[i].Berat - Baru.Berat;

        if (selisih < 0) {
            selisih = selisih * -1;
        }
        
        if(strcmp (T[i].Nama, Baru.Nama) == 0 && strcmp (T[i].Telp, Baru.Telp) == 0 && strcmp (T[i].Layanan, Baru.Layanan) == 0 && selisih < 0.001 && T[i].Waktu.Hari == Baru.Waktu.Hari && T[i].Waktu.Bulan == Baru.Waktu.Bulan && T[i].Waktu.Tahun == Baru.Waktu.Tahun){
            hasil = 1;
        }
    }
    return hasil;
}

float Biaya_Operasional_Per_Kg (char Layanan[], float Berat){
    float Tarif_Ops = 0;

    if (strcmp (Layanan, "Cuci Kering") == 0) {
        Tarif_Ops = 2000;
    } else if (strcmp (Layanan, "Cuci Setrika") == 0) {
        Tarif_Ops = 3000;
    } else if (strcmp (Layanan, "Express") == 0) {
        Tarif_Ops = 4500;
    }

    return Berat * Tarif_Ops;
}
