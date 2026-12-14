#include <stdio.h>
#include <string.h>

// Variabel GLobal
typedef struct {
    char ID[5];
    char Nama[51];
    char Telp[14];
    char Layanan[13];
    float Berat;
    float Biaya;
} Data_Transaksi;

// MODUL PROCEDURE
void Baca_Riwayat_Data (Data_Transaksi T[], int *n, int *valid);
void Buat_File_data_laundry (void);
void Input_Data (Data_Transaksi T[], int *n);
void Simpan_Data (Data_Transaksi T[], int *n, int *status);
void Bikin_ID (char *id_hasil, int *n);
void Tampilkan_Menu (void);
void Menu_Cetak_Data (Data_Transaksi T[], int *n);
void Opsi_Data_Yang_Akan_Ditampilkan (void);
void Tampilkan_Jenis_Layanan (void);
void Tampilkan_Semua (Data_Transaksi T[], int n);
void Tampilkan_Per_Layanan (Data_Transaksi T[], int n);
void Tampilkan_Rekap (Data_Transaksi T[], int n);
void Tampilkan_Perbandingan_Harga (float *Berat);    
void Tampilkan_Laporan_Laba (Data_Transaksi T[], int n);

// MODUL FUNCTION
float Biaya (int *Jenis_layanan, float *Berat);
int   Nama_Kosong (char Nama[]);
int   Hitung_Jumlah_Transaksi (int n);
float Hitung_Total_Berat (Data_Transaksi T[], int n);
int   Hitung_Jumlah_Diskon (Data_Transaksi T[], int n);
float Hitung_Total_Pendapatan (Data_Transaksi T[], int n);
float Biaya_Operasional_Per_Kg (char Layanan[]);
int   Cek_Input_Ganda (Data_Transaksi T[], int n, Data_Transaksi Baru); 

// PROGRAM UTAMA
int main(){
    Data_Transaksi Data[100];
    int Jumlah_Riwayat = 0;
    int pilihan = 0;
    int status = 1;

    Baca_Riwayat_Data(Data, &Jumlah_Riwayat, &status);              // Udah

    if (status) {
        for (pilihan = 0; pilihan != 3;) {
            
            printf ("Pilihan menu : ");
            scanf (" %d", &pilihan);

            if (pilihan == 1) {
                Input_Data (Data, &Jumlah_Riwayat);                 // Udah
                Simpan_Data (Data, &Jumlah_Riwayat, &status);       // Udah
                if (status == 0) {
                    printf ("error: Gagal menympan data ke file data_laundry.txt\n");
                    status = 1;
                }
            } else if (pilihan == 2) {
                Tampilkan_Riwayat (Data, &Jumlah_Riwayat);          // Belum
            } else if (pilihan != 3) {
                printf ("Opsi tersebut tidak tersedia\n");
            }

            printf ("tekan enter untuk kembali ke opsi menu utama\n");
            getchar();
        }
    } else if (!status) {
        printf ("Maaf, aplikasi mengalami kendala\n");
        printf ("tekan enter untuk keluar\n");
        getchar();
    }

    return 0;
}

// BODY MODUL PROCEDURE
void Tampilkan_Menu(){
    printf("=== MENU APLIKASI LAUNDRY ===\n");
    printf("1. Input Transaksi\n");
    printf("2. Cetak Data Laundry\n");
    printf("3. Keluar\n");
}

void Baca_Riwayat_Data (Data_Transaksi T[], int *n, int *valid) {
    Data_Transaksi temp;
    char pilihan = 0;

    *n = 0;
    *valid = 1;

    FILE *file;
    file = fopen ("data_laundry.txt", "r");
    if (file == NULL) {
        printf ("error: Gagal membuka file data_laundry\n");
        while (pilihan != 'Y' && pilihan != 'N') {
            printf ("ingin membuat file data baru? (Y/N) : ");
            scanf (" %c", &pilihan);

            if (pilihan != 'Y' && pilihan != 'N') {
                printf ("Hanya menerima jawaban Y (yes) atau N (no)\n");
            }
        }

        if (pilihan == 'Y') {
            Buat_File_data_laundry ();
        } else if (pilihan == 'N') {
            *valid = 0;
        }

    } else if (file != NULL) {
        fscanf (file, " %4[^|] | %50[^|] | %13[^|] | %12[^|] | %f | %f\n", temp.ID, temp.Nama, temp.Telp, temp.Layanan, &temp.Berat, &temp.Biaya);
        while (!feof(file)) {
            (*n)++;
            T[*n - 1] = temp;
            fscanf (file, " %4[^|] | %50[^|] | %13[^|] | %12[^|] | %f | %f\n", temp.ID, temp.Nama, temp.Telp, temp.Layanan, &temp.Berat, &temp.Biaya);
        }
        fclose (file);
    }
}

void Input_Data (Data_Transaksi T[], int *n) {
    Data_Transaksi temp;
    int Layanan;
    int Valid = 0;
    char Validasi = 0;

    while (Validasi != 'Y') {
        fflush(stdin);

        printf ("Input...\n");

        printf ("Nama Pelanggan    : ");
        scanf (" %50[^\n]", temp.Nama);

        printf ("No. Telepon       : ");
        scanf (" %13[^\n]", temp.Telp);

        temp.Berat = 0;
        while (temp.Berat <= 0) {
            printf ("Berat Laundry (kg) : ");
            scanf (" %f", &temp.Berat);
            if (temp.Berat <= 0) {
                printf ("Berat harus lebih beras dari 0!\n");
            }
        }

        while (!Valid) {
            Valid = 0;
            printf ("Pilih Jenis Layanan...\n");
            printf ("1. Cuci Kering\n");
            printf ("2. Cuci Setrika\n");
            printf ("3. Express\n");

            printf ("Pilihan : ");
            scanf (" %d", &Layanan);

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
                temp.Biaya = Biaya (&Layanan, &temp.Berat);
                Valid = 1;
            } else {
                printf ("Layanan tidak tersedia, mohon pilih layanan yang tersedia\n");
            }
        }
        printf ("Total Biaya       : %.0f\n", temp.Biaya);

        Bikin_ID (temp.ID, n);
        printf ("ID Transaksi      : %s\n", temp.ID);

        while (Validasi != 'Y' && Validasi != 'N') {
            printf ("ingin membuat file data baru? (Y/N) : ");
            scanf (" %c", &Validasi);

            if (Validasi != 'Y' && Validasi != 'N') {
                printf ("Hanya menerima jawaban Y (yes) atau N (no)\n");
            }
        }
    }

    T[*n + 1] = temp;
    (*n)++;
}

void Simpan_Data (Data_Transaksi T[], int *n, int *status) {
    FILE *file;
    file = fopen ("data_laundry.txt", "a");
    if (file == NULL) {
        printf ("error: Gagal membuka file data_laundry.txt\n");
        *status = 0;
    } else {
        fprintf (file, "%s|%s|%s|%s|%.3f|%.0f\n", T[*n].ID, T[*n].Nama, T[*n].Telp, T[*n].Layanan, T[*n].Berat, T[*n].Biaya);
        fclose(file);
        *status = 1;
    }
}

void Tampilkan_Riwayat (Data_Transaksi T[], int *n) {
    if (!(*n)) {
        printf ("Belum ada transaksi\n");
    } else {
        
    }
}

void Buat_File_data_laundry () {
    FILE *file;
    file = fopen ("data_laundry.txt", "w");

    if (file == NULL) {
        printf("error: Gagal membuat file data_laundry");
    } else {
        fclose(file);
    }
}

// BODY MODUL FUNCTION

float Biaya (int *Jenis_layanan, float *Berat) {
    int Tarif;
    float Hasil;
    switch (*Jenis_layanan) {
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

    Hasil = (*Berat) * Tarif;

    if (*Berat > 5) {
        Hasil -= (Hasil * 10)/100;
    }

    return Hasil;
}

void Bikin_ID (char *id_hasil, int *n) {
    sprintf(id_hasil, "L%03d", *n + 1);
}
