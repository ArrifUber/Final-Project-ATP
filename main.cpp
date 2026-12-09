// Final Project ATP 2026 - Package Delivery Management System
// Bagian Cikal Ghifari Pamungkas (5027261017):
// FR11 Bubble Sort (berat), FR12 Selection Sort (biaya),
// FR13 - FR14 rekursi total berat & biaya terkirim, dan menu utama
// Catatan: file ini hanya berisi bagian Cikal. Program lengkap ada di package_delivery_system.cpp

#include <iostream>
#include <string>

using namespace std;

const int MAX = 100;

// Struktur data utama buat satu paket pengiriman
struct Package {
    string id;          // ID unik paket (tidak boleh berubah)
    string sender;      // Nama pengirim
    string recipient;   // Nama penerima
    string destination; // Tujuan pengiriman
    double weight;      // Berat paket dalam kg (harus > 0)
    double cost;        // Biaya pengiriman (harus > 0)
    string status;      // Status: "PENDING", "QUEUED", atau "COMPLETED"
};

// Node di singly linked list yang menyimpan data paket dan pointer ke node berikutnya
struct Node {
    Package data;
    Node* next;
};

// Pointer head: sumber data utama seluruh paket
Node* head = nullptr;

// ==========================================
// PROTOTYPE FUNGSI ANGGOTA LAIN (isi ada di file lengkap)
// ==========================================
// Nopal (FR01 - FR05)
void addPackage();
void displayAll();
void editPackage();
void deletePackage();
void searchPackage();

// Arif (FR06 - FR08)
void enqueuePackage();
void processNext();
void displayQueue();

// Haris (FR09 - FR10)
void displayHistory();
void undoLast();

// ==========================================
// SORTING & REKURSI FR11 - FR14 (Cikal)
// ==========================================
// FR11: Bubble Sort berdasarkan berat (ascending); yang ditukar isi data, pointer next tetap (BR08)
// Kompleksitas Bubble Sort: Time O(n^2) (dua loop bersarang, n(n-1)/2 perbandingan), Auxiliary Space O(1)
void bubbleSortByWeight() {
    if (head == nullptr || head->next == nullptr) {
        return; //Node gak ada / Node cuma 1 (gak perlu sort)
    }

    int n = 0;
    Node* cur = head;
    while (cur != nullptr) {
        n++;
        cur = cur->next;
    } //loop dari linked list buat dapetin jumlah node (n)

    for (int i = 0; i < n-1; i++) { //Bubble sort
        cur = head;
        for (int j = 0; j < n-i-1; j++) {
            if (cur->data.weight > cur->next->data.weight) {
                Package temp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = temp;
            }
            cur = cur->next;
        }
    }
}

// FR12: Selection Sort berdasarkan biaya pengiriman (ascending)
void selectionSortByCost() {
    if (head == nullptr || head->next == nullptr) {
        return; //Node gak ada / Node cuma 1 (gak perlu sort)
    }

    for (Node* i = head; i->next != nullptr; i = i->next) { //Selection sort
        Node* minNode = i;
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if (j->data.cost < minNode->data.cost) {
                minNode = j;
            }
        }
        if (minNode != i) {
            Package temp = i->data;
            i->data = minNode->data;
            minNode->data = temp;
        }
    }
}

// FR13: Total berat paket terkirim (COMPLETED) secara rekursif
// Kompleksitas: Time O(n) (satu panggilan per node), Auxiliary Space O(n) (n+1 frame di call stack)
double totalWeightRec(Node* n) {
    if (n == nullptr) {
        return 0; //List habis / kosong (BR12)
    }

    double current = 0;
    if (n->data.status == "COMPLETED") {
        current = n->data.weight;
    }

    return current + totalWeightRec(n->next);
}

// FR14: Total biaya paket terkirim (COMPLETED) secara rekursif
double totalCostRec(Node* n) {
    if (n == nullptr) {
        return 0; //List habis / kosong (BR12)
    }

    double current = 0;
    if (n->data.status == "COMPLETED") {
        current = n->data.cost;
    }

    return current + totalCostRec(n->next);
}

// ==========================================
// MENU UTAMA (Cikal)
// ==========================================

// Membaca pilihan menu 0-14; mengembalikan -1 jika input tidak valid (BR11), -2 jika input habis
int readMenuChoice() {
    string line;
    cout << "Pilih menu: ";
    if (!getline(cin, line)) {
        return -2;
    }

    int start = 0;
    int end = (int)line.size() - 1;
    while (start <= end && (line[start] == ' ' || line[start] == '\t')) start++;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r')) end--;

    if (start > end || end - start + 1 > 2) {
        return -1;
    }

    int value = 0;
    for (int i = start; i <= end; i++) {
        if (line[i] < '0' || line[i] > '9') {
            return -1;
        }
        value = value * 10 + (line[i] - '0');
    }

    if (value > 14) {
        return -1;
    }
    return value;
}

void showMenu() {
    cout << "\n========================================\n";
    cout << "   PACKAGE DELIVERY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << " 1. Tambah paket baru\n";
    cout << " 2. Tampilkan seluruh paket\n";
    cout << " 3. Ubah paket (PENDING)\n";
    cout << " 4. Hapus paket (PENDING)\n";
    cout << " 5. Cari paket berdasarkan ID\n";
    cout << " 6. Masukkan paket ke antrean\n";
    cout << " 7. Proses paket berikutnya\n";
    cout << " 8. Tampilkan antrean paket\n";
    cout << " 9. Tampilkan riwayat pengiriman\n";
    cout << "10. Batalkan pengiriman terakhir (undo)\n";
    cout << "11. Urutkan paket berdasarkan berat\n";
    cout << "12. Urutkan paket berdasarkan biaya pengiriman\n";
    cout << "13. Hitung total berat paket terkirim\n";
    cout << "14. Hitung total biaya paket terkirim\n";
    cout << " 0. Keluar\n";
    cout << "========================================\n";
}

void freeAllNodes() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    cout.precision(2);
    cout << fixed;

    while (true) {
        showMenu();
        int choice = readMenuChoice();

        if (choice == -2) {
            cout << "\nInput berakhir. Program selesai.\n";
            break;
        }

        switch (choice) {
            case 1:  addPackage(); break;
            case 2:  displayAll(); break;
            case 3:  editPackage(); break;
            case 4:  deletePackage(); break;
            case 5:  searchPackage(); break;
            case 6:  enqueuePackage(); break;
            case 7:  processNext(); break;
            case 8:  displayQueue(); break;
            case 9:  displayHistory(); break;
            case 10: undoLast(); break;
            case 11:
                if (head == nullptr) {
                    cout << "[Info] Data paket kosong. Tidak ada yang diurutkan.\n";
                } else {
                    bubbleSortByWeight();
                    cout << "[Berhasil] Paket diurutkan berdasarkan berat (ascending).\n";
                    displayAll();
                }
                break;
            case 12:
                if (head == nullptr) {
                    cout << "[Info] Data paket kosong. Tidak ada yang diurutkan.\n";
                } else {
                    selectionSortByCost();
                    cout << "[Berhasil] Paket diurutkan berdasarkan biaya pengiriman (ascending).\n";
                    displayAll();
                }
                break;
            case 13:
                cout << "Total berat paket terkirim: " << totalWeightRec(head) << " kg\n";
                break;
            case 14:
                cout << "Total biaya paket terkirim: " << totalCostRec(head) << "\n";
                break;
            case 0:
                cout << "Terima kasih. Program selesai.\n";
                freeAllNodes();
                return 0;
            default:
                cout << "[Gagal] Pilihan tidak valid. Masukkan angka 0-14.\n";
        }
    }

    freeAllNodes();
    return 0;
}
