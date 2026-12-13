#include <stdio.h>

struct data{
    char id;
    char nama;
    char telp;
    char layanan;
    float berat;
    float biaya;
};

void baca_riwayat_data(transaksi);
void input_data(transaksi);
void simpan_data(transaksi);
void tampilkan_riwayat(transaksi);
void buat_file_data();
float biaya(float berat);
char buat_id(int n);




int main(){
    struct data transaksi[100];
}
