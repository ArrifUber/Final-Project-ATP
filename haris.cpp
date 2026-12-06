#include <iostream>
#include <iomanip>
#include <string>
using namespace std;


const int MAX = 100;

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