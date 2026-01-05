#ifndef LNF_H
#define LNF_H

#include <iostream> 
#include <fstream> //untuk baca/tulis file data.txt
#include <vector> //untuk simpan kumpulan data barang
#include <algorithm> //untuk ubah string ke lowercase
#include <sstream> //untuk pisah data dari file berdasarkan '|'
#include <cctype> //untuk fungsi tolower untuk pencarian tidak case-sensitive
using namespace std;


struct Item {
    int id;
    string name;
    string type;      // "lost" atau "found"
    string location;
    string date;
    string status;    // "available", "claimed"
    string contact;
};

struct BSTNode {
    Item data;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(Item item);
};
// untuk variabel global bisa dipakai di banyak file
extern BSTNode* root;
extern int nextId;

void clearInput();
vector<string> split(string str, char delimiter);
string toLower(string str);
BSTNode* insertBST(BSTNode* node, Item item);
void inorderTraversal(BSTNode* node, string type = "");
BSTNode* searchBST(BSTNode* node, int id);
void inorderSave(BSTNode* node, vector<Item>& sortedItems);
void checkItems(BSTNode* node, string type, bool& found);
void autoMatchTraversal(BSTNode* node, int currentId, string targetName, string targetType);
void searchTraversal(BSTNode* node, string keyword);
void statsTraversal(BSTNode* node, int& lost, int& found, int& available, int& claimed);
void loadData();
void saveData();
void reportItem(bool isLost);
void showItems(string type);
void claimItem();
void showAllItems();
void searchItem();
void deleteItem();
void adminMenu();

#endif