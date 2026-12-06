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
bool isQueueFull();
bool isQueueEmpty();
bool enqueueId(const string& id);
bool dequeueId(string& id);
void enqueuePackage();
void processNext();
void displayQueue();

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
