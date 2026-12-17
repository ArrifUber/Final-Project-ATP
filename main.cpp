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
// LINKED LIST & VALIDASI FR01 - FR05 (Nopal)
// ==========================================

// Membersihkan sisa karakter pada buffer input sampai karakter newline
void clearInputBuffer() {
    char c;
    while (cin.get(c) && c != '\n') {
    }
}

// Membaca baris teks non-kosong (tidak boleh kosong atau hanya berisi spasi)
string readNonEmptyLine (const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline (cin, value);

        // Jika aliran input gagal, hentikan perulangan
        if (cin.fail()) {
            cin.clear();
            return "";
        }

        // Cek apakah ada minimal satu karakter non_spasi / non-tab
        bool hasNonSpace = false;
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] != ' ' && value[i] != '\t') {
                hasNonSpace = true;
                break;
            }
        }

        if (!value.empty() && hasNonSpace) {
            return value;
        }

        cout << "Input tidak boleh kosong. Silakan coba lagi.\n";
    }
}

// Membaca angka bertipe double yang wajib bernilai > 0
double readPositiveDouble (const string& prompt) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        cin >> value;

        // Jika input sudah habis (EOF), hentikan agar tidak loop tanpa akhir
        if (cin.eof()) {
            return -1.0;
        }
        
        // Jika input bukan angka / <= 0, reset cin terus buang sisa karakter
        if (cin.fail() || value <= 0.0) {
            cout << "Input harus berupa angka lebih dari 0\n";
            cin.clear();
            clearInputBuffer();
            continue;
        }
        
        // Buang sisa karakter sampai newline setelahnya
        clearInputBuffer();
        return value;
    }
}

// Mencari node paket berdasarkan ID, mengembalikan nullptr jika tidak ada atau list kosong
// Kompleksitas search: Time O(n) (worst case menelusuri seluruh node), Auxiliary Space O(1)
Node* findById (const string& id) {
    Node* curr = head; // Dari node pertama

    while (curr != nullptr) {
        if (curr->data.id == id) {
            return curr; // Ketemu, kembalikan alamat node
        }
        curr = curr->next; // Lanjut ke node berikutnya
    }

    return nullptr;
}

// FR01: Menambahkan paket baru dengan validasi ID unik, angka wajib positif, dan status awal "PENDING"
void addPackage() {
    Package pkg;

    // Pastikan Package ID belum pernah dipakai (BR01)
    while (true) {
        pkg.id = readNonEmptyLine ("Masukkan Package ID: ");
        if (pkg.id.empty()) {
            return;
        }

        if (findById(pkg.id) != nullptr) {
            cout << "[Gagal] Package ID '" << pkg.id << "' sudah digunakan.\n";
        } else {
            break;
        }
    }

    pkg.sender = readNonEmptyLine ("Masukkan Nama Pengirim: ");
    pkg.recipient = readNonEmptyLine ("Masukkan Nama Penerima: ");
    pkg.destination = readNonEmptyLine ("Masukkan Tujuan Pengiriman: ");
    pkg.weight = readPositiveDouble ("Masukkan Berat Paket (kg, > 0): ");
    pkg.cost = readPositiveDouble ("Masukkan Biaya Pengiriman (> 0): ");
    pkg.status = "PENDING"; // Status awal wajib "PENDING" (BR02)

    // Batalkan jika input berakhir di tengah pengisian
    if (cin.eof()) {
        return;
    }

    // Alokasikan node baru di heap dan isi datanya
    Node* newNode = new Node;
    newNode->data = pkg;
    newNode->next = nullptr;

    // Masukkan node baru ke posisi paling terakhir linked list
    if (head == nullptr) {
        head = newNode;
    } else {
        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next; 
        }
        curr->next = newNode;
    }

    cout << "[Berhasil] Paket '" << pkg.id << "' ditambahkan dengan status PENDING.\n";
}

// FR02: Menampilkan seluruh paket beserta detail dan statusnya
void displayAll() {
    if (head == nullptr) {
        cout << "[Info] Belum ada data paket yang tersimpan.\n";
        return;
    }

    cout << "\n=== DAFTAR SELURUH PAKET ===\n";
    Node* curr = head;
    int nomor = 1;

    while (curr != nullptr) {
        cout << nomor << ". ID          : " << curr->data.id << "\n";
        cout << "   Pengirim    : " << curr->data.sender << "\n";
        cout << "   Penerima    : " << curr->data.recipient << "\n";
        cout << "   Tujuan      : " << curr->data.destination << "\n";
        cout << "   Berat       : " << curr->data.weight << " kg\n";
        cout << "   Biaya       : " << curr->data.cost << "\n";
        cout << "   Status      : " << curr->data.status << "\n";
        cout << "-----------------------------\n";

        curr = curr->next;
        ++nomor;
    }
}

// FR03: Mengubah data paket HANYA jika statusnya masih "PENDING" (BR03)
void editPackage() {
    if (head == nullptr) {
        cout << "[Info] Data paket kosong. Tidak ada paket yang bisa diubah.\n";
        return;
    }

    string targetId = readNonEmptyLine("Masukkan Package ID yang akan diubah: ");
    Node* target = findById(targetId);

    if (target == nullptr) {
        cout << "[Gagal] Paket dengan ID '" << targetId << "' tidak ditemukan.\n";
        return;
    }

    // Tolak pengeditan jika paket sudah masuk QUEUED atau COMPLETED
    if (target->data.status != "PENDING") {
        cout << "[Gagal] Paket berstatus '" << target->data.status << "' tidak dapat diubah.\n";
        return;
    }

    // ID dan status tidak diubah (BR01). Tampung dulu perubahan sementara di 'updated'
    Package updated = target->data;
    bool changed = false;

    while (true) {
        cout << "\n--- PILIH DATA YANG INGIN DIUBAH (" << updated.id << ") ---\n";
        cout << "1. Nama Pengirim     (saat ini: " << updated.sender << ")\n";
        cout << "2. Nama Penerima     (saat ini: " << updated.recipient << ")\n";
        cout << "3. Tujuan Pengiriman (saat ini: " << updated.destination << ")\n";
        cout << "4. Berat Paket       (saat ini: " << updated.weight << " kg)\n";
        cout << "5. Biaya Pengiriman  (saat ini: " << updated.cost << ")\n";
        cout << "6. Ubah semua data\n";
        cout << "0. Selesai & Simpan\n";
        cout << "9. Batal\n";

        string choice = readNonEmptyLine("Pilih (0-6, 9): ");
        if (choice.empty() || cin.eof()) {
            return;
        }

        if (choice == "1") {
            updated.sender = readNonEmptyLine("Masukkan Nama Pengirim baru: ");
            changed = true;
        } else if (choice == "2") {
            updated.recipient = readNonEmptyLine("Masukkan Nama Penerima baru: ");
            changed = true;
        } else if (choice == "3") {
            updated.destination = readNonEmptyLine("Masukkan Tujuan Pengiriman baru: ");
            changed = true;
        } else if (choice == "4") {
            updated.weight = readPositiveDouble("Masukkan Berat Paket baru (kg, > 0): ");
            changed = true;
        } else if (choice == "5") {
            updated.cost = readPositiveDouble("Masukkan Biaya Pengiriman baru (> 0): ");
            changed = true;
        } else if (choice == "6") {
            updated.sender = readNonEmptyLine("Masukkan Nama Pengirim baru: ");
            updated.recipient = readNonEmptyLine("Masukkan Nama Penerima baru: ");
            updated.destination = readNonEmptyLine("Masukkan Tujuan Pengiriman baru: ");
            updated.weight = readPositiveDouble("Masukkan Berat Paket baru (kg, > 0): ");
            updated.cost = readPositiveDouble("Masukkan Biaya Pengiriman baru (> 0): ");
            changed = true;
        } else if (choice == "0") {
            break;
        } else if (choice == "9") {
            cout << "[Info] Perubahan dibatalkan.\n";
            return;
        } else {
            cout << "[Gagal] Pilihan tidak valid. Silakan pilih 0-6 atau 9.\n";
            continue;
        }

        if (cin.eof()) {
            return;
        }
    }

    if (changed) {
        target->data = updated;
        cout << "[Berhasil] Data paket '" << target->data.id << "' diperbarui.\n";
    } else {
        cout << "[Info] Tidak ada data yang diubah.\n";
    }
}

// FR04: Menghapus paket HANYA jika statusnya "PENDING" (BR03), lalu membebaskan memorinya
void deletePackage() {
    if (head == nullptr) {
        cout << "[Info] Data paket kosong. Tidak ada paket yang bisa dihapus.\n";
        return;
    }

    string targetId = readNonEmptyLine("Masukkan Package ID yang akan dihapus: ");
    Node* curr = head;
    Node* prev = nullptr;

    // Cari node target sambil mempertahankan pointer prev untuk menyambung ulang rantai
    while (curr != nullptr && curr->data.id != targetId) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[Gagal] Paket dengan ID '" << targetId << "' tidak ditemukan.\n";
        return;
    }

    // Tolak penghapusan jika status bukan "PENDING"
    if (curr->data.status != "PENDING") {
        cout << "[Gagal] Paket berstatus '" << curr->data.status << "' tidak dapat dihapus.\n";
        return;
    }

    // Lepaskan node dari singly linked list
    if (prev == nullptr) {
        head = curr->next; // Node berada di head
    } else {
        prev->next = curr->next; // Node berada di tengah atau akhir
    }

    delete curr; 
    cout << "[Berhasil] Paket '" << targetId << "' dihapus.\n";
}

// FR05: Mencari paket berdasarkan ID lalu menampilkan detailnya
void searchPackage() {
    if (head == nullptr) {
        cout << "[Info] Data paket kosong. Tidak ada paket yang bisa dicari.\n";
        return;
    }

    string targetId = readNonEmptyLine("Masukkan Package ID yang dicari: ");
    Node* target = findById(targetId);

    if (target == nullptr) {
        cout << "[Gagal] Paket dengan ID '" << targetId << "' tidak ditemukan.\n";
        return;
    }

    cout << "\n=== DETAIL PAKET ===\n";
    cout << "ID          : " << target->data.id << "\n";
    cout << "Pengirim    : " << target->data.sender << "\n";
    cout << "Penerima    : " << target->data.recipient << "\n";
    cout << "Tujuan      : " << target->data.destination << "\n";
    cout << "Berat       : " << target->data.weight << " kg\n";
    cout << "Biaya       : " << target->data.cost << "\n";
    cout << "Status      : " << target->data.status << "\n";
}

// ==========================================
// PROTOTYPE STACK (dipakai queue sebelum didefinisikan)
// ==========================================
bool isStackFull();
bool isStackEmpty();
bool pushId(const string& id);
bool popId(string& id);
void displayHistory();
void undoLast();

// ==========================================
// QUEUE FR06 - FR08 (Arif)
// ==========================================
string queueArray[MAX]; // Set Array untuk queue

int frontIndex = -1;
int rearIndex = -1;

// Cek apakah queue penuh
bool isQueueFull() {
    return (rearIndex + 1) % MAX == frontIndex;
}

// Cek apakah queue kosong
bool isQueueEmpty() {
    return frontIndex == -1;
}

// Memasukkan packageId ke queue, lalu mengembalikan nilai boolean
// Kompleksitas enqueue: Time O(1) (hanya update index circular), Auxiliary Space O(1)
bool enqueueId(const string& id) {
    if (isQueueFull()) {
        return false;
    }

    if (isQueueEmpty()) {
        frontIndex = 0;
        rearIndex = 0;
    } else {
        rearIndex = (rearIndex + 1) % MAX;
    }

    queueArray[rearIndex] = id;
    return true;
}

// Mengeluarkan packageId dari queue, lalu mengembalikan nilai boolean
bool dequeueId(string& id) {
    if (isQueueEmpty()) {
        return false;
    }

    id = queueArray[frontIndex];

    if (frontIndex == rearIndex) {
        frontIndex = -1;
        rearIndex = -1;
    } else {
        frontIndex = (frontIndex + 1) % MAX;
    }

    return true;
}

// FR06: Memasukkan paket berstatus PENDING ke queue (BR04)
void enqueuePackage() {
    if (isQueueFull()) {
        cout << "[Gagal] Antrean pengiriman barang sudah penuh (maksimal " << MAX << " paket)\n";
        return;
    }

    string id = readNonEmptyLine("Masukkan ID Package yang akan diantrekan: ");

    Node* target = findById(id);
    if (target == nullptr) {
        cout << "[Gagal] Paket dengan ID '" << id << "' tidak ditemukan\n";
        return;
    }

    if (target->data.status != "PENDING") {
        cout << "[Gagal] Paket tidak bisa dimasukkan ke antrean karena berstatus '" << target->data.status << "' (status harus PENDING)\n";
        return;
    }

    if (enqueueId(id)) {
        target->data.status = "QUEUED";
        cout << "[Berhasil] Paket '" << id << "' berhasil masuk ke antrean\n";
    }
}

// FR07: Memproses paket terdepan (FIFO), status jadi COMPLETED dan ID di-push ke stack (BR05)
void processNext() {
    if (isQueueEmpty()) {
        cout << "[Info] Tidak ada paket dalam antrean untuk diproses\n";
        return;
    }

    if (isStackFull()) {
        cout << "[Gagal] Riwayat pengiriman penuh! Proses dibatalkan\n";
        return;
    }

    string id;
    if (dequeueId(id)) {
        Node* target = findById(id);

        if (target != nullptr) {
            target->data.status = "COMPLETED";
        }

        pushId(id);
        cout << "[Berhasil] Paket '" << id << "' telah diproses dan selesai dikirim\n";
    }
}

// FR08: Menampilkan isi queue dari depan ke belakang (FIFO)
void displayQueue() {
    if (isQueueEmpty()) {
        cout << "[Info] Antrean pengiriman saat ini kosong\n";
        return;
    }

    cout << "\n=== DAFTAR ANTREAN PENGIRIMAN ===\n";
    int i = frontIndex;
    int urutan = 1;

    while (true) {
        Node* pkg = findById(queueArray[i]);
        if (pkg != nullptr) {
            cout << urutan++ << ". [" << pkg->data.id << "] " << pkg->data.sender << " -> " << pkg->data.recipient << " | Tujuan: " << pkg->data.destination << " | Berat: " << pkg->data.weight << " kg\n";
        }

        // Kalau sudah di elemen terakhir, keluar loop
        if (i == rearIndex) break;
        i = (i + 1) % MAX;
    }
    cout << "=================================================\n";
}

// ==========================================
// STACK FR09 - FR10 (Haris)
// ==========================================
string st[MAX];   // isi stack: hanya ID paket
int top = -1;     // -1 berarti stack kosong

bool isStackFull()  { return top == MAX - 1; }
bool isStackEmpty() { return top == -1; }

// Kompleksitas push: Time O(1), Auxiliary Space O(1)
bool pushId(const string& id) {
    if (isStackFull()) return false;   // BR10
    top++;
    st[top] = id;
    return true;
}

bool popId(string& id) {
    if (isStackEmpty()) return false;  // BR09
    id = st[top];
    top--;
    return true;
}

// FR09: riwayat dari terbaru ke terlama (LIFO, BR06)
void displayHistory() {
    if (isStackEmpty()) { cout << "Riwayat pengiriman kosong.\n"; return; }
    cout << "Riwayat pengiriman (terbaru -> terlama):\n";
    int no = 1;
    for (int i = top; i >= 0; i--) {   // dibaca dari atas, tidak di-pop
        Node* n = findById(st[i]);
        cout << "  " << no++ << ". " << st[i];
        if (n) cout << " | " << n->data.recipient << " | " << n->data.destination
                    << " | " << n->data.status;
        cout << "\n";
    }
}

// FR10: undo = pop dari stack lalu antrekan ulang (BR07)
void undoLast() {
    if (isStackEmpty()) {                       // BR09
        cout << "Tidak ada pengiriman yang bisa di-undo.\n";
        return;
    }
    if (isQueueFull()) {                        // BR10: cek SEBELUM pop
        cout << "Gagal: antrean penuh, undo dibatalkan.\n";
        return;
    }
    string id;
    popId(id);
    enqueueId(id);                              // masuk ke BELAKANG queue
    Node* n = findById(id);
    if (n) n->data.status = "QUEUED";
    cout << "Undo: paket " << id << " kembali ke antrean (QUEUED).\n";
}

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

void deleteCompletedPackage(){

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
            case 15:
                cout << "Berhasil menghapus status completed packet";
                deleteCompletedPackage();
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