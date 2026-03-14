#include<iostream>
#include<stdio.h>
#include<string.h>
using namespace std;

struct Karyawan{
    char id[10];
    char nama[50];
};
Karyawan data_karyawan[100];

struct Barang{
    char nama[50];
    int harga;
    int stok;
};
Barang data_barang[100];

int jumlah_barang = 0;

void bubbleSort(Barang arr[], int n){

    for(int i = 0; i<n-1; i++){
        for(int j = 0; j<n-i-1; j++){

            if(arr[j].harga > arr[j+1].harga){

                Barang temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int pisahkan_data(Barang arr[], int low, int high){

    int pivot = arr[high].harga;
    int i = low-1;

    for(int j = low; j < high; j++){

        if(arr[j].harga > pivot){

            i++;

            Barang temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    Barang temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;

    return i+1;
}

void quickSort(Barang arr[], int low, int high){

    if(low<high){

        int pi=pisahkan_data(arr,low,high);

        quickSort(arr,low,pi-1);
        quickSort(arr,pi+1,high);
    }
}


void sequentialSearch(char key[]){

    for(int i = 0; i < jumlah_barang; i++){

        if(strcmp(key,data_barang[i].nama)==0){

            cout<<"\nData ditemukan\n";
            cout<<"Nama  : "<<data_barang[i].nama<<endl;
            cout<<"Harga : "<<data_barang[i].harga<<endl;
            cout<<"Stok  : "<<data_barang[i].stok<<endl;

            return;
        }
    }

    cout<<"\nBarang tidak ditemukan\n";
}

int binarySearch(char key[]){

    int kiri = 0;
    int kanan = jumlah_barang - 1;

    while(kiri <= kanan){

        int tengah = (kiri + kanan)/2;

        int hasil_banding = strcmp(key,data_barang[tengah].nama);

        if(hasil_banding == 0)
            return tengah;

        else if(hasil_banding < 0)
            kanan = tengah - 1;

        else
            kiri = tengah + 1;
    }

    return -1;
}

void lihat_data_barang(){

    FILE *file = fopen("barang.txt","r");

    jumlah_barang = 0;

    if(file == NULL)
        return;

    while(fscanf(file,"%s %d %d", data_barang[jumlah_barang].nama, &data_barang[jumlah_barang].harga, &data_barang[jumlah_barang].stok)!=EOF){
        jumlah_barang++;
    }

    fclose(file);
}

void tambah_barang(){

    FILE *file = fopen("barang.txt","a");

    if(file == NULL){

        cout<<"File tidak bisa dibuka!\n";
        return;
    }

    int jumlah;

    cout<<"\nJumlah barang yang ditambahkan : ";
    cin>>jumlah;

    Barang *ptr = data_barang;

    for(int i = 0; i < jumlah; i++){

        cout<<"\nData barang ke "<< i + 1 << endl;

        cout<<"Nama Barang : ";
        cin>>(ptr + i)->nama;

        cout<<"Harga       : ";
        cin>>(ptr + i)->harga;

        cout<<"Stok        : ";
        cin>>(ptr + i)->stok;

        fprintf(file,"%s %d %d\n",(ptr + i)->nama, (ptr + i)->harga, (ptr + i)->stok);
    }

    fclose(file);

    cout<<"\nData berhasil disimpan\n";
}

void lihatBarang(){

    lihat_data_barang();

    if(jumlah_barang == 0){

        cout<<"\nBelum ada data barang\n";
        return;
    }

    int metode;

    cout<<"\nPilih Metode Pengurutan :\n";
    cout<<"1. Ascending (Bubble Sort)\n";
    cout<<"2. Descending (Quick Sort)\n";
    cout<<"Pilihan : ";
    cin>>metode;

    if(metode == 1){
        bubbleSort(data_barang,jumlah_barang);
    }else{
        quickSort(data_barang,0,jumlah_barang-1);
	}

    cout<<"\n=========================================\n";
    cout<<"           DATA BARANG TOKO\n";
    cout<<"=========================================\n";

    cout<<"Nama\t\tHarga\t\tStok\n";

    for(int i = 0; i < jumlah_barang; i++){

        cout<<data_barang[i].nama<<"\t\t" <<data_barang[i].harga<<"\t\t"<<data_barang[i].stok<<endl;
    }
}

void editBarang(){

    lihat_data_barang();

    char cari[50];

    cout<<"\nNama barang yang ingin diedit : ";
    cin>>cari;

    int ketemu = 0;

    for(int i = 0; i < jumlah_barang; i++){

        if(strcmp(cari,data_barang[i].nama) == 0){

            cout<<"\nData lama\n";
            cout<<"Nama  : "<<data_barang[i].nama<<endl;
            cout<<"Harga : "<<data_barang[i].harga<<endl;
            cout<<"Stok  : "<<data_barang[i].stok<<endl;

            cout<<"\nMasukkan data baru\n";

            cout<<"Nama  : ";
            cin>>data_barang[i].nama;

            cout<<"Harga : ";
            cin>>data_barang[i].harga;

            cout<<"Stok  : ";
            cin>>data_barang[i].stok;

            ketemu = 1;
        }
    }

    if(!ketemu){

        cout<<"\nBarang tidak ditemukan\n";
        return;
    }

    FILE *file = fopen("barang.txt","w");

    for(int i = 0; i < jumlah_barang; i++){

        fprintf(file,"%s %d %d\n", data_barang[i].nama, data_barang[i].harga, data_barang[i].stok);
    }
    fclose(file);

    cout<<"\nData berhasil diubah!\n";
}

void cariBarang(){

    lihat_data_barang();

    int metode;

    cout<<"\nPillih Metode Pencarian\n";
    cout<<"1. Sequential Search\n";
    cout<<"2. Binary Search\n";
    cout<<"Pilihan : ";
    cin>>metode;

    char key[50];

    cout<<"Masukkan Nama barang yang dicari : ";
    cin>>key;

    if(metode == 1){

        sequentialSearch(key);
    }
    else{

        bubbleSort(data_barang,jumlah_barang);

        int hasil = binarySearch(key);

        if(hasil!=-1){

            cout<<"\nData ditemukan\n";
            cout<<"Nama  : "<<data_barang[hasil].nama<<endl;
            cout<<"Harga : "<<data_barang[hasil].harga<<endl;
            cout<<"Stok  : "<<data_barang[hasil].stok<<endl;
        }else{
            cout<<"\nData tidak ditemukan\n";
        }
    }
}


void tambahKaryawan(){

    FILE *file = fopen("karyawan.txt","a");

    if(file == NULL){

        cout<<"File tidak bisa dibuka\n";
        return;
    }

    int jumlah;

    cout<<"\nJumlah karyawan : ";
    cin>>jumlah;

    Karyawan *ptr = data_karyawan;

    for(int i = 0; i < jumlah; i++){

        cout<<"\nData karyawan ke "<< i + 1 << endl;

        cout<<"ID   : ";
        cin>>(ptr+i)->id;

        cout<<"Nama : ";
        cin>>(ptr+i)->nama;

        fprintf(file,"%s %s\n",
        (ptr+i)->id,
        (ptr+i)->nama);
    }

    fclose(file);
    cout<<"\nData berhasil disimpan\n";
}

void lihatKaryawan(){

    FILE *file = fopen("karyawan.txt","r");

    if(file == NULL){

        cout<<"\nBelum ada data karyawan\n";
        return;
    }

    Karyawan temp;

    cout<<"\n=================================\n";
    cout<<"         DATA KARYAWAN\n";
    cout<<"=================================\n";

    while(fscanf(file,"%s %s",temp.id,temp.nama)!=EOF){
        cout<<"ID   : "<<temp.id<<endl;
        cout<<"Nama : "<<temp.nama<<endl;
        cout<<"------------------------------\n";
    }

    fclose(file);
}

void cariKaryawan(){

    FILE *file = fopen("karyawan.txt","r");

    if(file == NULL){

        cout<<"\nFile tidak ditemukan\n";
        return;
    }

    char cari[10];
    int ketemu=0;

    cout<<"\nMasukkan ID karyawan : ";
    cin>>cari;

    Karyawan temp;

    while(fscanf(file,"%s %s",temp.id,temp.nama)!=EOF){
        if(strcmp(cari,temp.id)==0){
            cout<<"\nData ditemukan\n";
            cout<<"ID   : "<<temp.id<<endl;
            cout<<"Nama : "<<temp.nama<<endl;
            ketemu=1;
        }
    }

    if(!ketemu)
        cout<<"\nData tidak ditemukan\n";

    fclose(file);
}


void menuAdmin(){

    int pilih;

    do{

        cout<<"\n========== HAI ADMIN ==========\n";
        cout<<"1. Tambah Data Karyawan\n";
        cout<<"2. Lihat Data Karyawan\n";
        cout<<"3. Cari Data Karyawan\n";
        cout<<"4. Logout\n";
        cout<<"Pilihan : ";
        cin>>pilih;

        switch(pilih){

            case 1: tambahKaryawan(); 
            break;
            case 2: lihatKaryawan(); 
            break;
            case 3: cariKaryawan(); 
            break;
        }

    }while(pilih != 4);
}

void loginAdmin(){

    char user[20];
    char pass[20];

    cout<<"\nLOGIN ADMIN\n";

    cout<<"Username : ";
    cin>>user;

    cout<<"Password : ";
    cin>>pass;

    if(strcmp(user,"admin") == 0 && strcmp(pass,"123") == 0){

        cout<<"\nLogin berhasil\n";
        menuAdmin();
    }
    else{

        cout<<"\nAnda Bukan Admin!\n";
    }
}

void menuKaryawan(){

    int pilih;

    do{

        cout<<"\n========== NIHAO KARYAWAN ==========\n";
        cout<<"1. Tambah Barang\n";
        cout<<"2. Lihat Barang\n";
        cout<<"3. Edit Barang\n";
        cout<<"4. Cari Barang\n";
        cout<<"5. Logout\n";
        cout<<"Pilihan : ";
        cin>>pilih;

        switch(pilih){

            case 1: tambah_barang(); 
            break;
            case 2: lihatBarang(); 
            break;
            case 3: editBarang(); 
            break;
            case 4: cariBarang(); 
            break;
        }

    }while(pilih != 5);
}

void menuUtama(){

    int pilih;

    do{

        cout<<"\n====================================\n";
        cout<<"        WELCOME TO COCOA HEAVEN\n";
        cout<<"====================================\n";

        cout<<"1. Login Admin\n";
        cout<<"2. Menu Karyawan\n";
        cout<<"3. Keluar\n";

        cout<<"Pilihan : ";
        cin>>pilih;

        switch(pilih){

            case 1: loginAdmin(); 
            break;
            case 2: menuKaryawan(); 
            break;
            case 3: cout<<"\nProgram selesai\n"; 
            break;
            default: cout<<"\nPilihan tidak tersedia\n";
        }

    }while(pilih!=3);
}



int main(){

    menuUtama();

    return 0;
}
