#include "LnF.h"

// DEFINISI variabel global (hanya sekali di sini)
BSTNode* root = nullptr;
int nextId = 1;

// implementasi konstruktor BSTNode
BSTNode::BSTNode(Item item) {
    data = item;
    left = right = nullptr;
}

// fungsi untuk membersihkan buffer input
void clearInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

// fungsi untuk memisahkan string berdasarkan delimiter
vector<string> split(string str, char delimiter) {
    vector<string> result;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        result.push_back(token);
    }
    return result;
}

// fungsi untuk mengubah string menjadi lowercase
string toLower(string str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

// fungsi untuk memasukkan item ke dalam BST berdasarkan nama barang
BSTNode* insertBST(BSTNode* node, Item item) {
    if (node == nullptr) {
        return new BSTNode(item);
    }
    
    // insert berdasarkan nama barang (ascending)
    if (item.name < node->data.name) {
        node->left = insertBST(node->left, item);
    } else {
        node->right = insertBST(node->right, item);
    }
    
    return node;
}

// fungsi untuk traversal inorder pada BST, bisa filter by type
void inorderTraversal(BSTNode* node, string type) {
    if (node == nullptr) return;
    
    inorderTraversal(node->left, type);
    
    // jika type kosong, tampilkan semua. jika tidak, filter by type
    if (type.empty() || node->data.type == type) {
        if (node->data.status == "available") {
            cout << "ID: " << node->data.id 
                 << " | Nama: " << node->data.name 
                 << " | Tipe: " << node->data.type
                 << " | Lokasi: " << node->data.location 
                 << " | Tanggal: " << node->data.date << endl;
        }
    }
    
    inorderTraversal(node->right, type);
}

// fungsi untuk mencari item berdasarkan ID di BST
BSTNode* searchBST(BSTNode* node, int id) {
    if (node == nullptr) return nullptr;
    if (node->data.id == id) return node;
    
    BSTNode* leftResult = searchBST(node->left, id);
    if (leftResult != nullptr) return leftResult;
    
    return searchBST(node->right, id);
}

// fungsi helper untuk menyimpan data dengan traversal inorder
void inorderSave(BSTNode* node, vector<Item>& sortedItems) {
    if (node == nullptr) return;
    inorderSave(node->left, sortedItems);
    sortedItems.push_back(node->data);
    inorderSave(node->right, sortedItems);
}

// fungsi helper untuk mengecek keberadaan barang berdasarkan tipe
void checkItems(BSTNode* node, string type, bool& found) {
    if (node == nullptr) return;
    checkItems(node->left, type, found);
    if (node->data.type == type && node->data.status == "available") {
        found = true;
    }
    checkItems(node->right, type, found);
}

// fungsi untuk auto-match barang dengan nama sama
void autoMatchTraversal(BSTNode* node, int currentId, string targetName, string targetType) {
    if (node == nullptr) return;
    
    autoMatchTraversal(node->left, currentId, targetName, targetType);
    
    if (node->data.id != currentId && 
        node->data.name == targetName &&
        node->data.type != targetType &&
        node->data.status == "available") {
        node->data.status = "claimed";
        cout << "Barang pasangan (ID: " << node->data.id 
             << ") juga diklaim otomatis.\n";
    }
    
    autoMatchTraversal(node->right, currentId, targetName, targetType);
}

// fungsi untuk traversal mencari barang berdasarkan keyword
void searchTraversal(BSTNode* node, string keyword) {
    if (node == nullptr) return;
    
    searchTraversal(node->left, keyword);
    
    string itemNameLower = toLower(node->data.name);
    string keywordLower = toLower(keyword);
    
    if (itemNameLower.find(keywordLower) != string::npos && node->data.status == "available") {
        cout << "ID: " << node->data.id 
             << " | Nama: " << node->data.name 
             << " | Tipe: " << node->data.type
             << " | Lokasi: " << node->data.location 
             << " | Status: " << node->data.status << endl;
    }
    
    searchTraversal(node->right, keyword);
}

// fungsi untuk traversal menghitung statistik
void statsTraversal(BSTNode* node, int& lost, int& found, int& available, int& claimed) {
    if (node == nullptr) return;
    
    statsTraversal(node->left, lost, found, available, claimed);
    
    if (node->data.type == "lost") lost++;
    if (node->data.type == "found") found++;
    if (node->data.status == "available") available++;
    if (node->data.status == "claimed") claimed++;
    
    statsTraversal(node->right, lost, found, available, claimed);
}

// ================= FUNGSI DELETE ================= //

// fungsi untuk mencari node dengan nilai terkecil di subtree
BSTNode* findMinNode(BSTNode* node) {
    while (node && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// fungsi untuk menghapus node dari BST berdasarkan ID
BSTNode* deleteBST(BSTNode* node, int id, bool& found) {
    if (node == nullptr) return node;
    
    if (id < node->data.id) {
        node->left = deleteBST(node->left, id, found);
    }
    else if (id > node->data.id) {
        node->right = deleteBST(node->right, id, found);
    }
    else {
        found = true;
        
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        
        BSTNode* temp = findMinNode(node->right);
        node->data = temp->data;
        node->right = deleteBST(node->right, temp->data.id, found);
    }
    return node;
}

// fungsi untuk menghapus barang berdasarkan ID (untuk admin)
void deleteItem() {
    int id;
    cout << "\n=== HAPUS BARANG ===\n";
    cout << "Masukkan ID barang yang akan dihapus: ";
    cin >> id;
    clearInput();
    
    cout << "Apakah Anda yakin ingin menghapus barang ini? (y/n): ";
    char confirm;
    cin >> confirm;
    clearInput();
    
    if (confirm != 'y' && confirm != 'Y') {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }
    
    bool found = false;
    BSTNode* originalRoot = root;
    root = deleteBST(root, id, found);
    
    if (found) {
        saveData();
        cout << "Barang dengan ID " << id << " berhasil dihapus.\n";
    } else {
        root = originalRoot;
        cout << "Barang dengan ID " << id << " tidak ditemukan.\n";
    }
}

// ================= FILE OPERATIONS ================= //

// fungsi untuk memuat data dari file ke BST
void loadData() {
    ifstream file("data.txt");
    if (!file) return;
    
    string line;
    while (getline(file, line)) {
        vector<string> tokens = split(line, '|');
        if (tokens.size() < 7) continue;
        
        Item item;
        item.id = stoi(tokens[0]);
        item.name = tokens[1];
        item.type = tokens[2];
        item.location = tokens[3];
        item.date = tokens[4];
        item.status = tokens[5];
        item.contact = tokens[6];
        
        root = insertBST(root, item);
        
        if (item.id >= nextId) nextId = item.id + 1;
    }
    file.close();
}

// fungsi untuk menyimpan data dari BST ke file
void saveData() {
    ofstream file("data.txt");
    vector<Item> sortedItems;
    
    // inorder traversal untuk mendapatkan data terurut
    inorderSave(root, sortedItems);
    
    for (auto &item : sortedItems) {
        file << item.id << "|" << item.name << "|" << item.type << "|"
             << item.location << "|" << item.date << "|" 
             << item.status << "|" << item.contact << "\n";
    }
    file.close();
}

// ================= CORE FUNCTIONS ================= //

// fungsi untuk melaporkan barang hilang atau ditemukan
void reportItem(bool isLost) {
    Item item;
    item.id = nextId++;
    item.type = isLost ? "lost" : "found";
    item.status = "available";
    
    cout << "\n=== LAPOR BARANG " << (isLost ? "HILANG" : "DITEMUKAN") << " ===\n";
    cout << "Nama Barang: ";
    clearInput();
    getline(cin, item.name);
    
    cout << "Lokasi: ";
    getline(cin, item.location);
    
    cout << "Tanggal (DD-MM): ";
    getline(cin, item.date);
    
    cout << "Kontak Anda: ";
    getline(cin, item.contact);
    
    root = insertBST(root, item);
    saveData();
    cout << "Laporan berhasil. ID: " << item.id << endl;
}

// fungsi untuk menampilkan barang berdasarkan tipe (lost/found)
void showItems(string type) {
    cout << "\n=== BARANG " << (type == "lost" ? "HILANG" : "DITEMUKAN") << " ===\n";
    inorderTraversal(root, type);
    
    bool found = false;
    checkItems(root, type, found);
    
    if (!found) {
        cout << "Tidak ada barang " << (type == "lost" ? "hilang" : "ditemukan") << ".\n";
    }
}

// fungsi untuk mengklaim barang berdasarkan ID
void claimItem() {
    int id;
    cout << "\n=== KLAIM BARANG ===\n";
    cout << "Masukkan ID barang: ";
    cin >> id;
    clearInput();
    
    BSTNode* foundNode = searchBST(root, id);
    
    if (foundNode != nullptr && foundNode->data.status == "available") {
        cout << "\nBarang ditemukan:\n";
        cout << "Nama: " << foundNode->data.name << endl;
        cout << "Tipe: " << foundNode->data.type << endl;
        cout << "Lokasi: " << foundNode->data.location << endl;
        cout << "Tanggal: " << foundNode->data.date << endl;
        cout << "Kontak: " << foundNode->data.contact << endl;
        
        cout << "\nKlaim barang ini? (y/n): ";
        char choice;
        cin >> choice;
        clearInput();
        
        if (choice == 'y' || choice == 'Y') {
            foundNode->data.status = "claimed";
            autoMatchTraversal(root, id, foundNode->data.name, foundNode->data.type);
            saveData();
            cout << "Klaim berhasil.\n";
        } else {
            cout << "Klaim dibatalkan.\n";
        }
    } else {
        cout << "Barang tidak ditemukan atau sudah diklaim.\n";
    }
}

// fungsi untuk menampilkan semua barang yang tersedia
void showAllItems() {
    cout << "\n=== SEMUA BARANG (TERURUT BERDASARKAN NAMA) ===\n";
    inorderTraversal(root);
}

// fungsi untuk mencari barang berdasarkan nama
void searchItem() {
    string keyword;
    cout << "\n=== CARI BARANG ===\n";
    cout << "Masukkan nama barang: ";
    clearInput();
    getline(cin, keyword);
    
    cout << "\nHasil Pencarian:\n";
    searchTraversal(root, keyword);
}

// ================= ADMIN FUNCTIONS ================= //

// fungsi untuk menu admin dengan password
void adminMenu() {
    string password;
    cout << "\nPassword Admin: ";
    clearInput();
    getline(cin, password);
    
    if (password != "admin123") {
        cout << "Password salah.\n";
        return;
    }
    
    int choice;
    do {
        cout << "\n=== ADMIN MENU ===\n";
        cout << "1. Lihat Semua Barang\n";
        cout << "2. Statistik\n";
        cout << "3. Cari Barang\n";
        cout << "4. Update Status Barang\n";
        cout << "5. Hapus Barang\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> choice;
        clearInput();
        
        switch(choice) {
            case 1: showAllItems(); break;
            case 2: {
                int lost = 0, found = 0, available = 0, claimed = 0;
                statsTraversal(root, lost, found, available, claimed);
                cout << "\n=== STATISTIK ===\n";
                cout << "Total Barang: " << (lost + found) << endl;
                cout << "Barang Hilang: " << lost << endl;
                cout << "Barang Ditemukan: " << found << endl;
                cout << "Barang Available: " << available << endl;
                cout << "Barang Claimed: " << claimed << endl;
                break;
            }
            case 3: searchItem(); break;
            case 4: {
                int id;
                string newStatus;
                cout << "ID Barang: ";
                cin >> id;
                clearInput();
                cout << "Status Baru (available/claimed): ";
                getline(cin, newStatus);
                
                BSTNode* node = searchBST(root, id);
                if (node != nullptr) {
                    node->data.status = newStatus;
                    saveData();
                    cout << "Status berhasil diubah.\n";
                } else {
                    cout << "Barang tidak ditemukan.\n";
                }
                break;
            }
            case 5: deleteItem(); break;
        }
    } while (choice != 0);
}