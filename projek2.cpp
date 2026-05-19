#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <iomanip>
using namespace std;

//deklarasi struct
struct Kamera {
	int id;
	char merk[30];
	char nama[30];
	int stok;
	int harga6;
	int harga12;
	Kamera *next;
};

Kamera *awal = NULL;
int n = 0;

// membaca data yang ada di file kamera.txt
void baca() {
	FILE *f;
	f = fopen("kamera.txt", "r");

	if (f == NULL) {
		cout << "File kamera.txt tidak ditemukan!\n";
		return;
	}

	Kamera *hapus = awal;
	while (hapus != NULL) {
		Kamera *tmp = hapus;
		hapus = hapus->next;
		delete tmp;
	}
	awal = NULL;
	n = 0;

	Kamera d;
	Kamera *ekor = NULL;

	while (fscanf(f, "%d %s %s %d %d %d", &d.id, d.merk, d.nama, &d.stok, &d.harga6, &d.harga12) != EOF) {
        
		Kamera *baru = new Kamera();
		baru->id = d.id;
        
		int i;
		for (i = 0; d.merk[i] != '\0'; i++) baru->merk[i] = d.merk[i];
		baru->merk[i] = '\0';
        
		for (i = 0; d.nama[i] != '\0'; i++) baru->nama[i] = d.nama[i];
		baru->nama[i] = '\0';
        
		baru->stok = d.stok;
		baru->harga6 = d.harga6;
		baru->harga12 = d.harga12;
		baru->next = NULL;

		if (awal == NULL) {
			awal = baru;
			ekor = baru;
		}
		else {
			ekor->next = baru;
			ekor = baru;
		}
		n++;
	}

	fclose(f);
}

// fungsi untuk menyimpan seluruh data kamera dari linked list ke file kamera.txt
void simpan() {
	FILE *f;
	f = fopen("kamera.txt", "w");

	Kamera *cur = awal;
	while (cur != NULL) {
		fprintf(f, "%d %s %s %d %d %d\n", cur->id, cur->merk, cur->nama, cur->stok, cur->harga6, cur->harga12);
		cur = cur->next;
	}

	fclose(f);
}

// fungsi untuk menyimpan satu data kamera baru tanpa hapus data yang sudah ada
void simpanSatu(Kamera k) {
    FILE *f;
    f = fopen("kamera.txt", "a");
    fprintf(f, "%d %s %s %d %d %d\n", k.id, k.merk, k.nama, k.stok, k.harga6, k.harga12);
    fclose(f);
}

// sorting data pakai bubble sort
void urut() {
	if (awal == NULL || awal->next == NULL) return;

	int jadi;
	Kamera *now;
	Kamera *ujung = NULL;

	do {
		jadi = 0;
		now = awal;

		while (now->next != ujung) {
			if (now->id > now->next->id) {
				// simpan data now
				int a = now->id;
				char b[30], c[30];
				int d, e, f;
                
				int i;
				for (i = 0; now->merk[i] != '\0'; i++) b[i] = now->merk[i];
				b[i] = '\0';
				for (i = 0; now->nama[i] != '\0'; i++) c[i] = now->nama[i];
				c[i] = '\0';
				d = now->stok;
				e = now->harga6;
				f = now->harga12;
                
				// now jadi next
				now->id = now->next->id;
				for (i = 0; now->next->merk[i] != '\0'; i++) now->merk[i] = now->next->merk[i];
				now->merk[i] = '\0';
				for (i = 0; now->next->nama[i] != '\0'; i++) now->nama[i] = now->next->nama[i];
				now->nama[i] = '\0';
				now->stok = now->next->stok;
				now->harga6 = now->next->harga6;
				now->harga12 = now->next->harga12;
                
				// next jadi now (pake simpanan)
				now->next->id = a;
				for (i = 0; b[i] != '\0'; i++) now->next->merk[i] = b[i];
				now->next->merk[i] = '\0';
				for (i = 0; c[i] != '\0'; i++) now->next->nama[i] = c[i];
				now->next->nama[i] = '\0';
				now->next->stok = d;
				now->next->harga6 = e;
				now->next->harga12 = f;
                
				jadi = 1;
			}
			now = now->next;
		}
		ujung = now;
	} 
	
	while (jadi);
}

// searching 

int cari(int x) {
	Kamera *cur = awal;
	int pos = 0;

	while (cur != NULL) {
		if (cur->id == x) {
			return pos;
		}
		cur = cur->next;
		pos++;
	}
	return -1;
}

Kamera* ambil(int pos) {
	Kamera *cur = awal;
	int i = 0;
	while (cur != NULL && i < pos) {
		cur = cur->next;
		i++;
	}
	return cur;
}

// tampilan login admin
int login() {
	char u[20];
	char p[20];

	cout << "============= LOGIN ADMIN =============\n";
	cout << "Username : ";
	cin >> u;
	cout << "Password : ";
	cin >> p;

	if (u[0]=='a' && u[1]=='d' && u[2]=='m' && u[3]=='i' && u[4]=='n' && u[5]=='\0' && p[0]=='1' && p[1]=='2' && p[2]=='3' && p[3]=='\0') {
		return 1;
	}

	cout << "Login gagal!\n";
	return 0;
}

// menampilkan data kamera
void tampil(char m[]) {
	cout << "\n============= DATA KAMERA =============\n";
	cout << left << setw(5) << "ID" << setw(12) << "MERK" << setw(20) << "NAMA" << setw(8) << "STOK" << setw(10) << "6 JAM" << setw(10) << "12 JAM" << endl;

	Kamera *cur = awal;
	while (cur != NULL) {
		int sama = 1;
		for (int j = 0; ; j++) {
			if (cur->merk[j] != m[j]) {
				sama = 0;
				break;
			}
			if (m[j] == '\0') break;
		}

		if (sama == 1) {
			cout << left << setw(5) << cur->id << setw(12) << cur->merk << setw(20) << cur->nama << setw(8) << cur->stok << setw(10) << cur->harga6 << setw(10) << cur->harga12 << endl;
		}
		cur = cur->next;
	}
}

// fungsi untuk kembali ke menu utama
void back() {
	char p;
	cout << "\nKembali ke menu utama? (y/n) : ";
	cin >> p;

	if (p == 'y' || p == 'Y') {
		system("cls");
	}
	else {
		exit(0);
	}
}

// fungsi untuk melihat list data produk
void lihat() {
	system("cls");
	int pilih;

	cout << "====== LIHAT PRODUK ======\n";
	baca();

	char listMerk[100][30];
	int jm = 0;

	Kamera *cur = awal;
	while (cur != NULL) {
		int ada = 0;
		for (int j = 0; j < jm; j++) {
			int sama = 1;
			for (int k = 0; ; k++) {
				if (listMerk[j][k] != cur->merk[k]) {
					sama = 0;
					break;
				}
				if (cur->merk[k] == '\0') break;
			}
			
			if (sama == 1) {
				ada = 1;
				break;
			}
		}
		if (ada == 0) {
			int i;
			for (i = 0; cur->merk[i] != '\0'; i++) {
				listMerk[jm][i] = cur->merk[i];
			}
			listMerk[jm][i] = '\0';
			jm++;
		}
		cur = cur->next;
	}

	for (int i = 0; i < jm; i++) {
		cout << i + 1 << ". " << listMerk[i] << endl;
	}
	cout << jm + 1 << ". Tambah Merk Baru\n";
	cout << "\nPilih : ";
	cin >> pilih;

	if (pilih == jm + 1) {
		Kamera k;
		k.next = NULL;
		cout << "Merk baru : ";
		cin >> k.merk;
		cout << "ID : ";
		cin >> k.id;
		cout << "Nama : ";
		cin >> k.nama;
        cout << "Stok : ";
        cin >> k.stok;
        cout << "Harga 6 Jam : ";
        cin >> k.harga6;
        cout << "Harga 12 Jam : ";
        cin >> k.harga12;
        simpanSatu(k);

        Kamera *baru = new Kamera();
        baru->id = k.id;
        int i;
        for (i = 0; k.merk[i] != '\0'; i++) baru->merk[i] = k.merk[i];
        baru->merk[i] = '\0';
        for (i = 0; k.nama[i] != '\0'; i++) baru->nama[i] = k.nama[i];
        baru->nama[i] = '\0';
        baru->stok = k.stok;
        baru->harga6 = k.harga6;
        baru->harga12 = k.harga12;
        baru->next = NULL;

        if (awal == NULL) {
            awal = baru;
        } else {
            Kamera *tmp = awal;
            while (tmp->next != NULL) tmp = tmp->next;
            tmp->next = baru;
        }
        n++;

        cout << "\nBerhasil ditambah!\n";
        back();
        return;
    }

    if (pilih < 1 || pilih > jm) {
        cout << "Salah!\n";
        back();
        return;
    }

    urut();
    tampil(listMerk[pilih - 1]);
    back();
}

// fungsi untuk mencari produk dengan input id
void cari() {
    system("cls");
    int x, pos;

    cout << "====== CARI PRODUK ======\n";
    baca();
    cout << "Masukkan ID : ";
    cin >> x;

    pos = cari(x);

    if (pos != -1) {
        Kamera *node = ambil(pos);
        cout << "\n====== DITEMUKAN ======\n";
        cout << "ID            : " << node->id << endl;
        cout << "Merk          : " << node->merk << endl;
        cout << "Nama          : " << node->nama << endl;
        cout << "Stok          : " << node->stok << endl;
        cout << "Harga 6 jam   : Rp" << node->harga6 << endl;
        cout << "Harga 12 jam  : Rp" << node->harga12 << endl;
    }
    else {
        cout << "\nTidak ditemukan!\n";
    }

    back();
}

// fungsi untuk menambahkan produk
void tambah() {
    system("cls");
    Kamera k;
    k.next = NULL;
    int pilih;

    cout << "====== TAMBAH PRODUK ======\n";
    baca();

    char listMerk[100][30];
    int jm = 0;

    Kamera *cur = awal;
    while (cur != NULL) {
        int ada = 0;
        for (int j = 0; j < jm; j++) {
            int sama = 1;
            for (int l = 0; ; l++) {
                if (listMerk[j][l] != cur->merk[l]) {
                    sama = 0;
                    break;
                }
                if (cur->merk[l] == '\0') break;
            }
            if (sama == 1) {
                ada = 1;
                break;
            }
        }
        if (ada == 0) {
            int i;
            for (i = 0; cur->merk[i] != '\0'; i++) {
                listMerk[jm][i] = cur->merk[i];
            }
            listMerk[jm][i] = '\0';
            jm++;
        }
        cur = cur->next;
    }

    for (int i = 0; i < jm; i++) {
        cout << i + 1 << ". " << listMerk[i] << endl;
    }
    cout << jm + 1 << ". Merk Baru\n";
    cout << "\nPilih : ";
    cin >> pilih;

    if (pilih == jm + 1) {
        cout << "Merk baru : ";
        cin >> k.merk;
    } else if (pilih >= 1 && pilih <= jm) {
        int i;
        for (i = 0; listMerk[pilih - 1][i] != '\0'; i++) {
            k.merk[i] = listMerk[pilih - 1][i];
        }
        k.merk[i] = '\0';
    }
    else {
        cout << "Salah!\n";
        back();
        return;
    }

    cout << "ID       : ";
    cin >> k.id;
    cout << "Nama     : ";
    cin >> k.nama;
    cout << "Stok     : ";
    cin >> k.stok;
    cout << "Harga 6  : ";
    cin >> k.harga6;
    cout << "Harga 12 : ";
    cin >> k.harga12;

    simpanSatu(k);

    Kamera *baru = new Kamera();
    baru->id = k.id;
    int i;
    for (i = 0; k.merk[i] != '\0'; i++) baru->merk[i] = k.merk[i];
    baru->merk[i] = '\0';
    for (i = 0; k.nama[i] != '\0'; i++) baru->nama[i] = k.nama[i];
    baru->nama[i] = '\0';
    baru->stok = k.stok;
    baru->harga6 = k.harga6;
    baru->harga12 = k.harga12;
    baru->next = NULL;

    if (awal == NULL) {
        awal = baru;
    }
    else {
        Kamera *tmp = awal;
        while (tmp->next != NULL) tmp = tmp->next;
        tmp->next = baru;
    }
    n++;

    cout << "\nBerhasil ditambah!\n";
    back();
}

// fungsi untuk mengubah data produk yang sudah tersimpan di file
void ubah() {
    system("cls");
    int x, pos, pil;

    cout << "====== UBAH DATA ======\n";
    baca();

    cout << "Masukkan ID Kamera : ";
    cin >> x;

    pos = cari(x);

    if (pos == -1) {
        cout << "Data tidak ditemukan!\n";
        back();
        return;
    }

    Kamera *node = ambil(pos);

    cout << "\n===== DATA LAMA =====\n";
    cout << "1. ID            : " << node->id << endl;
    cout << "2. Merk          : " << node->merk << endl;
    cout << "3. Nama          : " << node->nama << endl;
    cout << "4. Stok          : " << node->stok << endl;
    cout << "5. Harga 6 jam   : Rp" << node->harga6 << endl;
    cout << "6. Harga 12 jam  : Rp" << node->harga12 << endl;
    cout << "0. Selesai\n" << endl;

    do {
        cout << "\nPilih nomor (0 selesai) : ";
        cin >> pil;

        switch(pil) {
            case 1:
                cout << "ID baru : ";
                cin >> node->id;
                break;
            case 2:
                cout << "Merk baru : ";
                cin >> node->merk;
                break;
            case 3:
                cout << "Nama baru : ";
                cin >> node->nama;
                break;
            case 4:
                cout << "Stok baru : ";
                cin >> node->stok;
                break;
            case 5:
                cout << "Harga 6 jam baru : ";
                cin >> node->harga6;
                break;
            case 6:
                cout << "Harga 12 jam baru : ";
                cin >> node->harga12;
                break;
            case 0:
                break;
            default:
                cout << "Pilihan salah!\n";
        }
    }
    while(pil != 0);

    simpan();
    cout << "\nData berhasil diubah!\n";
    back();
}

// fungsi untuk menghapus data produk yang tersimpan di file
void hapus() {
    system("cls");
    int x, pos;
    char y;

    cout << "====== HAPUS DATA ======\n";
    baca();

    cout << "Masukkan ID Kamera : ";
    cin >> x;

    pos = cari(x);

    if (pos == -1) {
        cout << "Data tidak ditemukan!\n";
        back();
        return;
    }

    Kamera *node = ambil(pos);

    cout << "\n===== DATA YANG AKAN DIHAPUS =====\n";
    cout << "ID            : " << node->id << endl;
    cout << "Merk          : " << node->merk << endl;
    cout << "Nama      	   : " << node->nama << endl;
    cout << "Stok      	   : " << node->stok << endl;
    cout << "Harga 6 jam   : Rp" << node->harga6 << endl;
    cout << "Harga 12 jam  : Rp" << node->harga12 << endl;

    cout << "\nYakin hapus? (y/n) : ";
    cin >> y;

    if (y == 'y' || y == 'Y') {
        if (pos == 0) {
            Kamera *tmp = awal;
            awal = awal->next;
            delete tmp;
	}
		else {
            Kamera *prev = ambil(pos - 1);
			Kamera *tmp = prev->next;
			prev->next = tmp->next;
			delete tmp;
		}
		n--;
		simpan();
		cout << "\nData berhasil dihapus!\n";
	}
	else {
		cout << "\nHapus dibatalkan!\n";
	}

	back();
}

// fungsi untuk melakukan pesan sewa kamera
void pesan() {
	system("cls");
	int x, jam, pos;
	char nama[50];
    char alamat[100];

	cout << "====== PEMESANAN ======\n";
	baca();
	
	cout << "Nama Pemesan : ";
	cin.ignore();
	cin.getline(nama, 50);
	
	cout << "Alamat       : ";
	cin.getline(alamat, 100);
	
	cout << "\nMasukkan ID Kamera : ";
	cin >> x;

	pos = cari(x);

	if (pos == -1) {
		cout << "Data tidak ditemukan!\n";
        back();
        return;
	}

	Kamera *node = ambil(pos);

	if (node->stok <= 0) {
		cout << "Stok habis!\n";
		back();
		return;
	}

	cout << "Sewa 6 / 12 jam : ";
	cin >> jam;

	int total;
	if (jam == 6) {
		total = node->harga6;
	}
	else {
		total = node->harga12;
	}

	cout << "\n========================================\n";
	cout << "           STRUK PEMESANAN             \n";
	cout << "========================================\n";
	cout << "Nama Pemesan : " << nama << endl;
	cout << "Alamat       : " << alamat << endl;
	cout << "----------------------------------------\n";
	cout << "ID Kamera    : " << node->id << endl;
	cout << "Merk         : " << node->merk << endl;
	cout << "Nama Kamera  : " << node->nama << endl;
	cout << "Lama Sewa    : " << jam << " jam" << endl;
	cout << "----------------------------------------\n";
	cout << "Total Bayar  : Rp" << total << endl;
	cout << "========================================\n";

	node->stok--;
	simpan();
    
	cout << "\nStok berhasil dikurangi!\n";
	back();
}

// fungsi untuk melakukan pengembalian kamera
void kembali() {
	system("cls");
	int x, telat, pos;
	char nama[50];

	cout << "====== PENGEMBALIAN ======\n";
	baca();
    
	cout << "Nama Pemesan : ";
	cin.ignore();
	cin.getline(nama, 50);
    
	cout << "Masukkan ID Kamera : ";
	cin >> x;

	pos = cari(x);

	if (pos == -1) {
		cout << "Data tidak ditemukan!\n";
		back();
		return;
	}

	Kamera *node = ambil(pos);

	cout << "Jam terlambat : ";
	cin >> telat;

	cout << "\n========================================\n";
	cout << "          STRUK PENGEMBALIAN            \n";
	cout << "========================================\n";
	cout << "Nama Pemesan : " << nama << endl;
	cout << "----------------------------------------\n";
	cout << "Nama Kamera  : " << node->nama << endl;
	cout << "Terlambat    : " << telat << " jam" << endl;
	cout << "Denda/jam    : Rp10000" << endl;
	cout << "----------------------------------------\n";
	cout << "Total Denda  : Rp" << telat * 10000 << endl;
	cout << "========================================\n";

	node->stok++;
	simpan();
    
	cout << "\nStok berhasil ditambah!\n";
	back();
}

// fungsi main menu
int main() {
	if (!login()) {
		return 0;
	}

	system("cls");
	int m;

	do {
		cout << "============= SISTEM RENTAL KAMERA =============\n";
		cout << "1. Lihat Produk\n";
		cout << "2. Cari Produk\n";
		cout << "3. Tambah Produk\n";
		cout << "4. Ubah Data\n";
		cout << "5. Hapus Data\n";
		cout << "6. Pemesanan\n";
		cout << "7. Pengembalian\n";
		cout << "8. Exit\n";
		cout << "Pilih : ";
		cin >> m;

		switch(m) {
			case 1: lihat(); break;
			case 2: cari(); break;
			case 3: tambah(); break;
			case 4: ubah(); break;
			case 5: hapus(); break;
			case 6: pesan(); break;
			case 7: kembali(); break;
			case 8: cout << "Terima kasih!\n"; break;
			default: cout << "Pilihan salah!\n";
		}
	} 
	while(m != 8);

	return 0;
}
