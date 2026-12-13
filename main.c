#include <stdio.h>

typedef struct{
    char id[8];
    char nama[50];
    char telepon[16];
    char layanan[16];
    float berat;
    float biaya;
}transaksi;

void baca_riwayat_data(transaksi);
void input_data(transaksi *t);
void simpan_data(transaksi);
void tampilkan_riwayat(transaksi);
void buat_file_data();
float biaya(float berat);
char buat_id(char id[], int n);




int main(){
    transaksi t[100];
}
