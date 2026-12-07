#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;


// ==========================================
// LINKEDLIST FR01 - FR05
// ==========================================

// Struktur data utama buat satu paket pengiriman
struct Package {
    string id;          // ID unik paket (gaboleh berubah)
    string sender;      // Nama pengirim
    string recipient;   // Nama penerima
    string destination; // Tujuan pengirim
    string status;      // Status: "PENDING", "QUEUED", atau "COMPLETED"
    double weight;      // Berat paket dalam kg (harus > 0)
    double cost;        // Biaya pengiriman (harus > 0)
};

// Node di singly linked list yang nyimpen data paket dan pointer ke node berikutnya
struct Node {
    Package data;
    Node* next;
};

// Pointer head sumber data utama seluruh paket
Node* head = nullptr;

// Membersihkan sisa karakter pada buffer input sampai karakter newline
void clearInputBuffer() {
    char c;
    while (cin.get(c) && c != '\n') {
    }
}

// Membaa baris teks non-kosong agar tidak terlewat atau berisi spasi kosong aja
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
Node* findById (const string& id) {
    Node* curr = head; // Dari node pertama

    while (curr != nullptr) {
        if (curr->data.id == id) {
            return curr; //gasken hayuk, kembalikan alaat node
        }
        curr = curr->next; // Lanjutt node berikutnya
    }

    return nullptr;
}

// Menambahkan paket baru dengan validasi ID unik, angka wajib 'Ain, dan status awal "PENDING"
void addPackage() {
    Package pkg;

    // Pastiin package ID belum pernah dipake
    while (true) {
        pkg.id = readNonEmptyLine ("Masukkan Package ID: ");
        if (pkg.id.empty()) {
            return;
        }

        if (findById(pkg.id) != nullptr) {
            cout << "Nowey: Package ID '" << pkg.id << "' sudah digunakan.\n";
        } else {
            break;
        }
    }

    pkg.sender = readNonEmptyLine ("Masukkan Nama Pengirim: ");
    pkg.recipient = readNonEmptyLine ("Masukkan Nama penerima: ");
    pkg.destination = readNonEmptyLine ("Masukkan Tujuan Pengiriman: ");
    pkg.weight = readPositiveDouble ("Masukkan Berat Paket (kg, > 0): ");
    pkg.cost = readPositiveDouble ("Masukkan Biaya Pengirim (> 0): ");
    pkg.status = "PENDING"; // Status awal wajib "PENDING"

    // Alokasika node baru di heap dan isi datanya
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

    cout << "Paket '" << pkg.id << "' berhasil ditambahkan dengan status PENDING.\n";
}

// Menampilkan seluruh paket beserta detail dan statusnya
void displayAll() {
    if (head == nullptr) {
        cout << "Belum ada data paket yang tersimpan.\n";
        return;
    }

    cout.precision(2);
    cout << fixed;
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

// Mengubah data paket HANYA jika statusnya masih "PENDING"
void editPackage() {
    if (head == nullptr) {
        cout << "Data paket kosong. Tidak ad paket yang bisa diubah\n";
        return;
    }

    string targetId = readNonEmptyLine ("Masukkan Package ID yang akan diubah: ");
    Node* target = findById (targetId);

    if (target == nullptr) {
        cout << "Paket dengan ID '" << targetId << "' tidak ditemukan\n";
        return;
    }

    // Tolak pengeditan jika paket sudah masuk QUEUED atau COMPLETED
    if (target->data.status != "PENDING") {
        cout << "Nowey: Paket berstatus '" << target->data.status << "' tidak dapat diubah cihuyy\n";
        return;
    }

    // ID tidak diubah, field lain diperbarui dengan validasi yang sama
    target->data.sender = readNonEmptyLine("Masukkan Nama Pengirim baru: ");
    target->data.recipient = readNonEmptyLine("Masukkan Nama Penerima baru: ");
    target->data.destination = readNonEmptyLine("Masukkan Tujuan Pengiriman baru: ");
    target->data.weight = readPositiveDouble("Masukkan Berat Paket baru (kg, > 0): ");
    target->data.cost = readPositiveDouble("Masukkan Biaya Pengiriman baru (> 0): ");

    cout << "Data paket '" << target->data.id << "' berhasil diperbarui\n";
}

// Menghapus node paket HANYA jika statusnya "PENDING" teurs membebaskan memorinya
void deletePackage() {
    if (head == nullptr) {
        cout << "Data paket kosong. Tidak ada paket yang bisa dihapus.\n";
        return;
    }

    string targetId = readNonEmptyLine("Masukkan Package ID yang akan dihapus: ");
    Node* curr = head;
    Node* prev = nullptr;

    // Cari node target sambil pertahanin pointer prev untuk menyambung ulang rantai
    while (curr != nullptr && curr->data.id != targetId) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Paket dengan ID '" << targetId << "' tidak ditemukan.\n";
        return;
    }

    // Tolak penghapusan jika status bukan "PENDING"
    if (curr->data.status != "PENDING") {
        cout << "Nowey: Paket berstatus '" << curr->data.status << "' tidak dapat dihapus\n";
        return;
    }

    // Lepaskan node dari singly linked list
    if (prev == nullptr) {
        head = curr->next; // Node berada di head
    } else {
        prev->next = curr->next; // Node berada di tengah atau akhir
    }

    delete curr; 
    cout << "Paket '" << targetId << "' berhasil dihapus\n";
}

// ==========================================
// QUEUE FR06 - FR08
// ==========================================
string queueArray[MAX]; // Set Array untuk queue

int frontIndex = -1;
int rearIndex = -1;

// Cek apakah queue full
bool isQueueFull(){
    return frontIndex == -1;
};

// Cek apakah queue kosong
bool isQueueEmpty(){
    return (rearIndex + 1) % MAX == frontIndex;
};

// Memasukkan packageId ke queue, lalu mengembalikan nilai boolean
bool enqueueId(const string& id){
    if(isQueueFull()){
        return false;
    }

    if(isQueueEmpty){
        frontIndex = 0;
        rearIndex = 0;
    } else {
        rearIndex = (rearIndex + 1) % MAX;
    }

    queueArray[rearIndex] = id;
    return true;
};

// Mengeluarkan packageId dari queue, lalu mengembalikan nilai boolean
bool dequeueId(string& id){
    if(isQueueEmpty()){
        return false;
    }

    id = queueArray[frontIndex];

    if(frontIndex == rearIndex){
        frontIndex = -1;
        rearIndex = -1;
    } else {
        frontIndex = (frontIndex + 1) % MAX;
    }

    return true;
};

// Memasukkan nilai ID ke queue
void enqueuePackage(){
    if(isQueueFull()){
        cout << "[Gagal] Antrean pengiriman barang sudah penuh (maksimal " << MAX << " paket)\n";
        return;
    }

    string id;
    cout << "Masukkan ID Package yang akan di antrikan: ";
    cin >> id;
    
    Node* target = findById(id);
    if(target == nullptr){
        cout << "[Gagal] Paket dengan ID '" << id << "' tidak ditemukan\n";
        return;
    }

    if(target->data.status != "PENDING"){
        cout << "[Gagal] Paket tidak bisa dimasukkan ke antrian karena berstatus '" << target->data.status << "' (status harus PENDING)\n";
        return;
    }

    if(enqueueId(id)){
        target->data.status = "QUEUED";
        cout << "[Berhasil] Paket '" << id << "' berhasil masuk ke antrian\n";
        return;
    }
};

// Memproses paket (Fisrt-In-Fisrt-On)
void processNext(){
    if(isQueueEmpty()){
        cout << "[Info] Tidak ada paket dalam antrian untuk diproses\n";
    }

    if(isStackFull()){
        cout << "[Gagal] Riwayat pengirimsn penuh! Proses dibatalkan\n";
    }

    string id;
    if(dequeueId(id)){
        Node* target = findById(id);

        if(target != nullptr){
            target->data.status = "COMPLETED";
        }

        pushId(id);
        cout << "[Berhasil] Paket '" << id << "' telah diproses dan selesai dikirim\n";
    }
};

// Diplay urutan queue (Last In, First Out)
void displayQueue(){
    if(isQueueEmpty()){
        cout << "[Info] Antrian pengiriman saat ini kosong\n";
        return;
    }

    cout << "\n=== DAFTER ANTRIAN PENGIRIMAN ===\n";
    int i = frontIndex;
    int urutan = 1;

    while(true){
        Node* pkg = findById(queueArray[i]);
        if(pkg != nullptr){
            cout << urutan++ << ". [" << pkg->data.id << "] " << pkg->data.sender << "  -> " << pkg->data.recipient << " | Tujuan: " << pkg->data.destination << " | Berat: " << pkg->data.weight << " kg\n";
        }

        // Kalau sudah di elemen terakhir, keluar loop
        if (i == rearIndex) break;
        i = (i + 1) % MAX;
    }
    cout << "=================================================\n";
};

// ==========================================
// STACK FR09 - FR10
// ==========================================
string st[MAX];   // isi stack: hanya ID paket
int top = -1;     // -1 berarti stack kosong

bool isStackFull()  { return top == MAX - 1; }
bool isStackEmpty() { return top == -1; }

// push  ->  O(1) time, O(1) auxiliary space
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
// REPORTING FR11 - FR14
// ==========================================
void bubbleSortByWeight();
void selectionSortByCost();
double totalWeightRec(Node* n);
double totalCostRec(Node* n);


int main(){

}
