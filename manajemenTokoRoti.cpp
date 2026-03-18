#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
using namespace std;

struct roti{
    int id;
    char nama[60];
    int harga;
    int stok;
};

void quickSortHarga(roti data[], int start, int finish){
    int mulai = start, selesai = finish;
    int pivot = data[(start + finish) / 2].harga;
    
    while (mulai <= selesai){
        while (data[mulai].harga > pivot){
            mulai++;
        }
        while (data[selesai].harga < pivot){
            selesai--;
        }
        
        if (mulai <= selesai){
            swap(data[mulai], data[selesai]);
            mulai++;
            selesai--;
        }
    }
    if (start < selesai){
        quickSortHarga(data, start, selesai);
    }
    if (mulai < finish){
        quickSortHarga(data, mulai, finish);
    }
    
}

void quickSortId(roti data[], int start, int finish){
    int mulai = start, selesai = finish;
    int pivot = data[(start + finish) / 2].id;
    
    while (mulai <= selesai){
        while (data[mulai].id > pivot){
            mulai++;
        }
        while (data[selesai].id < pivot){
            selesai--;
        }
        
        if (mulai <= selesai){
            swap(data[mulai], data[selesai]);
            mulai++;
            selesai--;
        }
    }
    if (start < selesai){
        quickSortId(data, start, selesai);
    }
    if (mulai < finish){
        quickSortId(data, mulai, finish);
    }
    
}

int main(){
    roti dataRoti[100];
    int siapaAnda;
    string namaKaryawan = "Agustinus", passKaryawan = "kodok999" ;
    char next;
    
    do {
        do {
            cout << "\n===========================";
            cout << "\nWELCOME TO WARM LOAF BAKERY";
            cout << "\n===========================\n";
            cout << "1. Masuk Sebagai Karyawan" << endl;
            cout << "2. Masuk Sebagai Pembeli" << endl;
            cout << "Masukkan pilihanmu : ";
            cin >> siapaAnda;
            cout << endl;
            if (siapaAnda != 1 && siapaAnda != 2){
                cout << "Tidak ada di pilihan, ulangi!\n";
            }
        } while (siapaAnda != 1 && siapaAnda != 2);
        
        if (siapaAnda == 1){
            int pilihMenuBaker;
            char backMenu;
            
            cout << "\n--------Halo Karyawan--------\nSilahkan Login untuk lanjut!!\n" << endl;
            do {
                cout << "Masukkan Username : ";
                cin >> namaKaryawan;
                cout << "Masukkan Password : ";
                cin >> passKaryawan;
                if (namaKaryawan == "Agustinus" && passKaryawan == "kodok999"){
                    cout << "-------Login Berhasil!-------\n\n";
                    break;
                } else {
                    cout << "login gagal, silahkan ulangi!\n\n";
                }
            } while (namaKaryawan != "Agustinus" || passKaryawan != "kodok999");
            do{
                do{
                    cout << "=============";
                    cout << "\nWELCOME BAKER";
                    cout << "\n=============\n";
                    cout << "1. Tambah Menu Roti" << endl;
                    cout << "2. Lihat Menu Roti" << endl;
                    cout << "3. Edit Menu Roti" << endl;
                    cout << "4. Logout" << endl;
                    cout << "Pilih menu : ";
                    cin >> pilihMenuBaker;
                    if (pilihMenuBaker < 1 || pilihMenuBaker > 4){
                        cout << "Tidak ada di pilihan, ulangi!\n\n";
                    }
                } while (pilihMenuBaker < 1 || pilihMenuBaker > 4);
                
                if (pilihMenuBaker == 1){
                    int tambahRoti;
                    
                    FILE *bantuRoti;
                    bantuRoti = fopen("roti.txt", "a");
                    
                    cout << "\nMasukkan jumlah tambah data : ";
                    cin >> tambahRoti;
                    cout << endl;
                    
                    for (int i = 0; i < tambahRoti; i++){
                        cout << "ID roti : ";
                        cin >> dataRoti[i].id;
                        cout << "Nama Roti : ";
                        cin >> dataRoti[i].nama;
                        cout << "Harga Roti : ";
                        cin >> dataRoti[i].harga;
                        cout << "Stok Roti : ";
                        cin >> dataRoti[i].stok;
                        cout << endl;
                        fprintf(bantuRoti, "\n%d %s %d %d\n", dataRoti[i].id, dataRoti[i].nama, dataRoti[i].harga, dataRoti[i].stok);
                    }
                    fclose(bantuRoti);
                    cout << "\nData telah tersimpan\n";
                } else if (pilihMenuBaker == 2){
                    int jumlahDataRoti, pilihMetode;
                    
                    cout << "\nMasukkan jumlah data roti : ";
                    cin >> jumlahDataRoti;
                    cout << "Pilih Metode Lihat : " << endl;
                    cout << "1. Ascending" << endl;
                    cout << "2. Descending" << endl;
                    cout << "Masukkan pilihan : ";
                    cin >> pilihMetode;
                    cout << endl;
                    
                    if (pilihMetode == 1){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
                        
                        if (bantuRoti == NULL){
                            return 1;
                        }
                        
                        int jml = 0;
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        for (int i = 0; i < (jml - 1); i++){
                            for (int j = 0; j < (jml - 1 - i); j++){
                                if (dataRoti[j].harga > dataRoti[j+1].harga){
                                    swap(dataRoti[j], dataRoti[j+1]);
                                }
                            }
                        }
                        int i = 0;
                        while (i < jml){
                            cout << "ID Roti : " << dataRoti[i].id;
                            cout << "\nNama Roti : " << dataRoti[i].nama;
                            cout << "\nHarga Roti : " << dataRoti[i].harga;
                            cout << "\nStok Roti : " << dataRoti[i].stok;
                            cout << endl << endl;
                            i++;
                        }
                    } else if (pilihMetode == 2){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
                        
                        if (bantuRoti == NULL){
                            return 1;
                        }
                        
                        int jml = 0;
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        quickSortHarga(dataRoti, 0, jml-1);
                        
                        int i = 0;
                        while (i < jml){
                            cout << "ID Roti : " << dataRoti[i].id;
                            cout << "\nNama Roti : " << dataRoti[i].nama;
                            cout << "\nHarga Roti : " << dataRoti[i].harga;
                            cout << "\nStok Roti : " << dataRoti[i].stok;
                            cout << endl;
                            i++;
                        }
                    } else {
                        cout << "\nNggak ada di pilihan, ulang dong!\n";
                    }
                } else if (pilihMenuBaker == 3){
                    FILE *bantuRoti;
                    bantuRoti = fopen("roti.txt", "r");
                    
                    if (bantuRoti == NULL){
                        return 1;
                    }
                    int jml = 0;
                    while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                        jml++;
                    }
                    fclose(bantuRoti);
                    
                    int jumlahDataRoti;
                    cout << "masukkan jumlah data roti : ";
                    cin >> jumlahDataRoti;
                    
                    int idRoti;
                    cout << "masukkan id roti yang akan di edit : ";
                    cin >> idRoti;
                    
                    bool found = false;
                    for (int i = 0; i < jml; i++){
                        if (dataRoti[i].id == (idRoti)){
                            cout << "\nData ditemukan!" << endl;
                            cout << "\n=========";
                            cout << "\nData Lama";
                            cout << "\n=========\n";
                            cout << "Nama Roti : " << dataRoti[i].nama << endl;
                            cout << "Harga Roti : " << dataRoti[i].harga << endl;
                            cout << "Stok Roti : " << dataRoti[i].stok << endl;
                            
                            cout << "\n=========";
                            cout << "\nData Baru";
                            cout << "\n=========\n";
                            cout << "Nama Roti : ";
                            cin >> dataRoti[i].nama;
                            cout << "Harga Roti : ";
                            cin >> dataRoti[i].harga;
                            cout << "Stok Roti : ";
                            cin >> dataRoti[i].stok;
                            found = true;
                            break;
                        }
                    }
                    if (found){
                        bantuRoti = fopen("roti.txt", "w");
                        for (int i = 0; i < jml; i++){
                            fprintf(bantuRoti, "\n%d %s %d %d\n", dataRoti[i].id, dataRoti[i].nama, dataRoti[i].harga, dataRoti[i].stok);
                        }
                        fclose(bantuRoti);
                        cout << "\nData telah diperbarui!\n";
                    } else {
                        cout << "\nData tidak ditemukan!\n" << endl;
                    }
                } else {
                    break;
                }
                do{
                    cout << "Kembali ke menu? [y/n] : ";
                    cin >> backMenu;
                    cout << endl;
                } while (toupper(backMenu) != 'Y' && toupper(backMenu) != 'N');
                if (toupper(backMenu) == 'N'){
                    break;
                }
            } while (pilihMenuBaker >= 1 && pilihMenuBaker <= 3);
            cout << "\nTerima kasih Baker, selamat beristirahat\n" << endl;
        } else if (siapaAnda == 2){
            int pilihMenuBuyer, idBeliRoti, jumlahBeli;
            char backMenu;
            do{
                do{
                    cout << "\n=============";
                    cout << "\nWELCOME BUYER";
                    cout << "\n=============\n";
                    cout << "WELCOME BUYER!" << endl;
                    cout << "1. Cari Roti" << endl;
                    cout << "2. Beli Roti" << endl;
                    cout << "3. Invoice Roti" << endl;
                    cout << "4. Logout" << endl;
                    cout << "Masukkan pilihan menu : ";
                    cin >> pilihMenuBuyer;
                    if (pilihMenuBuyer < 1 || pilihMenuBuyer > 4){
                        cout << "Tidak ada di pilihan, ulangi!\n\n";
                    }
                } while (pilihMenuBuyer < 1 || pilihMenuBuyer > 4);
                
                if (pilihMenuBuyer == 1){
                    int jumlahDataRoti, pilihMetode;
                    string namaCariRoti;
                    
                    cout << "\nJumlah data roti : ";
                    cin >> jumlahDataRoti;
                    cout << "\nPilih metode lihat :" << endl;
                    cout << "1. Sequential" << endl;
                    cout << "2. Binary" << endl;
                    cout << "Masukkan metode : ";
                    cin >> pilihMetode;
                    cout << "\nNama roti yang akan dicari : ";
                    cin >> namaCariRoti;
                    
                    if (pilihMetode == 1){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
                        
                        int jml = 0;
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        bool found = false;
                        for (int i = 0; i < jml; i++){
                            if (namaCariRoti == dataRoti[i].nama){
                                found = true;
                                cout << "\nRoti ditemukan!" << endl;
                            }
                        }
                        if (found){
                            int i = 0;
                            while (i < jml){
                                cout << "\nID Roti : " << dataRoti[i].id;
                                cout << "\nNama Roti : " << dataRoti[i].nama;
                                cout << "\nHarga Roti : " << dataRoti[i].harga;
                                cout << "\nStok Roti : " << dataRoti[i].stok;
                                cout << endl;
                                i++;
                            }
                        } else {
                            cout << "\nRoti tidak ditemukan :(\n" << endl;
                        }
                    } else if (pilihMetode == 2){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
                        
                        int jml = 0;
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        int x = 0, y = jml, mid;
                        bool found = false;

                        while (!found && x <= y){
                            mid = (x + y) / 2;
                            int compare = strcmp(namaCariRoti.c_str(), dataRoti[mid].nama);
                            if (compare == 0){
                                found = true;
                                cout << "\nRoti ditemukan!" << endl;
                            } else {
                                if (compare > 0){
                                    x = mid + 1;
                                } else {
                                    y = mid - 1;
                                }
                            }
                        }
                        if (found){
                            int i = 0;
                            while (i < jml){
                                cout << "\nID Roti : " << dataRoti[i].id;
                                cout << "\nNama Roti : " << dataRoti[i].nama;
                                cout << "\nHarga Roti : " << dataRoti[i].harga;
                                cout << "\nStok Roti : " << dataRoti[i].stok;
                                cout << endl;
                                i++;
                            }
                        } else {
                            cout << "\nRoti tidak ditemukan :(\n" << endl;
                        }
                    }
                } else if (pilihMenuBuyer == 2){
                    int jumlahDataRoti, pilihMetode;
                    
                    cout << "\nMasukkan jumlah data roti : ";
                    cin >> jumlahDataRoti;
                    cout << "Pilih Metode Lihat : " << endl;
                    cout << "1. Ascending" << endl;
                    cout << "2. Descending" << endl;
                    cout << "Masukkan pilihan : ";
                    cin >> pilihMetode;
                    
                    int jml = 0;
                    if (pilihMetode == 1){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
    
                        if (bantuRoti == NULL){
                            return 1;
                        }
                        
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        for (int i = 0; i < (jml - 1); i++){
                            for (int j = 0; j < (jml - 1 - i); j++){
                                if (dataRoti[j].id > dataRoti[j+1].id){
                                    swap(dataRoti[j], dataRoti[j+1]);
                                }
                            }
                        }
                    } else if (pilihMetode == 2){
                        FILE *bantuRoti;
                        bantuRoti = fopen("roti.txt", "r");
                        
                        if (bantuRoti == NULL){
                            return 1;
                        }
                        while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[jml].id, dataRoti[jml].nama, &dataRoti[jml].harga, &dataRoti[jml].stok) != EOF){
                            jml++;
                        }
                        fclose(bantuRoti);
                        
                        quickSortId(dataRoti, 0, jml-1);
                        
                    } else {
                        cout << "Nggak ada di pilihan, ulang dong!\n";
                    }
                    int i = 0;
                    while (i < jml){
                        cout << "\nID Roti : " << dataRoti[i].id;
                        cout << "\nNama Roti : " << dataRoti[i].nama;
                        cout << "\nHarga Roti : " << dataRoti[i].harga;
                        cout << "\nStok Roti : " << dataRoti[i].stok;
                        cout << endl;
                        i++;
                    }
                    cout << "\nMasukkan ID Roti yang akan dibeli : ";
                    cin >> idBeliRoti;
                    cout << "Masukkkan jumlah roti yang dibeli : ";
                    cin >> jumlahBeli;
                    for (int i = 0; i < jml; i++){
                        if (dataRoti[i].id == idBeliRoti){
                            dataRoti[i].stok -= jumlahBeli;
                        }
                    }
                    cout << "\nPembelian berhasil! Silakan ke menu Invoice untuk cetak struk!\n";
                    //tambahan aja kak biar stoknya kurang heheheh
                    for (int i = 0; i < (jml - 1); i++){
                        for (int j = 0; j < (jml - 1 - i); j++){
                            if (dataRoti[j].id > dataRoti[j+1].id){
                                swap(dataRoti[j], dataRoti[j+1]);
                            }
                        }
                    }
                    FILE *bantuRoti;
                    bantuRoti = fopen("roti.txt", "w");
                    for (int i = 0; i < jml; i++){
                        fprintf(bantuRoti, "\n%d %s %d %d\n", dataRoti[i].id, dataRoti[i].nama, dataRoti[i].harga, dataRoti[i].stok);
                    }
                    fclose(bantuRoti);
                } else if (pilihMenuBuyer == 3){
                    FILE *bantuRoti;
                    bantuRoti = fopen("roti.txt", "r");
                    
                    if (bantuRoti == NULL){
                        return 1;
                    }
                    cout << "\n======STRUK PEMBELIAN======" << endl;
                    int i = 0;
                    while (fscanf(bantuRoti, "%d %s %d %d", &dataRoti[i].id, dataRoti[i].nama, &dataRoti[i].harga, &dataRoti[i].stok)){
                        if (dataRoti[i].id == idBeliRoti){
                            cout << "Nama Roti\t: " << dataRoti[i].nama << endl;
                            cout << "Harga Roti\t: " << dataRoti[i].harga << endl;
                            cout << "Jumlah\t\t: " << jumlahBeli << endl;
                            cout << "Total Harga\t: " << dataRoti[i].harga * jumlahBeli << endl;
                            break;
                        }
                        i++;
                    }
                    cout << "===========================" << endl;
                } else {
                    cout << "\nTerima kasih Baker, selamat beristirahat" << endl;
                    break;
                }
                do{
                    cout << "\nKembali ke menu? [y/n] : ";
                    cin >> backMenu;
                } while (toupper(backMenu) != 'Y' && toupper(backMenu) != 'N');
                if (toupper(backMenu) == 'N'){
                    break;
                }
            } while (toupper(backMenu) != 'N');  
        }
        do {
            cout << "lanjut program? [y/n] : ";
            cin >> next;
        } while (toupper(next) != 'N' && toupper(next) != 'Y');
    } while (toupper(next) != 'N');
    cout << "\nTHANKS BROK!";
}