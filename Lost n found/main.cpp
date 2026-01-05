#include "LnF.h"

// fungsi utama program
int main() {
    loadData();
    
    int choice;
    do {
        cout << "\n=== LOST & FOUND SYSTEM ===\n";
        cout << "1. Laporkan Barang Hilang\n";
        cout << "2. Laporkan Barang Ditemukan\n";
        cout << "3. Lihat Barang Hilang\n";
        cout << "4. Lihat Barang Ditemukan\n";
        cout << "5. Klaim Barang\n";
        cout << "6. Cari Barang\n";
        cout << "7. Admin Menu\n";
        cout << "0. Exit\n";
        cout << "Pilih: ";
        cin >> choice;
        
        switch(choice) {
            case 1: reportItem(true); break;
            case 2: reportItem(false); break;
            case 3: showItems("lost"); break;
            case 4: showItems("found"); break;
            case 5: claimItem(); break;
            case 6: searchItem(); break;
            case 7: adminMenu(); break;
            case 0: cout << "Terima kasih.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (choice != 0);
    
    return 0;
}