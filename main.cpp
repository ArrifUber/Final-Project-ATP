#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Package {
 string id;
 string sender; 
 string recipient;
 string destination;
 string status;
 double weight;
 double cost;
};

struct Node {
 Package data;
 Node* next;
};

Node* head = nullptr;

// ==========================================
// LINKEDLIST FR01 - FR05
// ==========================================
void addPackage();
void displayAll();
void editPackage();
void deletePackage();
Node* findById(const string& id);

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
bool isStackFull();
bool isStackEmpty();
bool pushId(const string& id);
bool popId(string& id);
void displayHistory();

// ==========================================
// REPORTING FR11 - FR14
// ==========================================
void undoLast();
void bubbleSortByWeight();
void selectionSortByCost();
double totalWeightRec(Node* n);
double totalCostRec(Node* n);


int main(){

}
