#include <stdio.h>

typedef struct{
    char id[8];
    char nama[50];
    char telepon[16];
    char layanan[16];
    float berat;
    float biaya;
}transaksi;

void baca_riwayat_data(transaksi T[], int *n);
void input_data(transaksi T[], int *n);
void simpan_data(transaksi T[], int n);
void tampilkan_riwayat(transaksi T[], int n);
float biaya(int jenis_layanan, float berat);
void bikin_ID(int n, char id[]);
void buat_file_data_laundry(void);
void tampilkan_menu(void);
void tampilkan_semua(transaksi T[], int n);
void tampilkan_per_layanan(transaksi T[], int n);
void tampilkan_rekap(transaksi T[], int n);
int hitung_jumlah_transaksi(int n);
float hitung_total_berat(transaksi T[], int n);
int hitung_jumlah_diskon(transaksi T[], int n);
long hitung_total_pendapatan(transaksi T[], int n);


int main(){
    transaksi T[100];
}
