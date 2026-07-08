#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// --- TERMINAL UI COLOR CODES ---
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// ---------------------------------------------------------
// 1. THE DATA STRUCTURE: Doubly Linked List Node
// We use a struct so members are public by default.
// Added a string ID to look like real financial data.
// ---------------------------------------------------------
struct TransactionNode {
    string txnId;
    double amount;
    long long timestamp; // Unix timestamp is better for time
    TransactionNode* prev;
    TransactionNode* next;

    // Constructor for cleaner initialization
    TransactionNode(string id, double amt, long long ts) {
        txnId = id;
        amount = amt;
        timestamp = ts;
        prev = nullptr;
        next = nullptr;
    }
};

// ---------------------------------------------------------
// 2. THE ENGINE: Object-Oriented Ledger Manager
// ---------------------------------------------------------
class ArbitrageLedger {
private:
    TransactionNode* head;
    TransactionNode* tail; // The secret weapon for backward traversal

public:
    ArbitrageLedger() {
        head = nullptr;
        tail = nullptr;
    }

    // INDUSTRY FLEX: Chronological Insertion
    // This handles network lag. If a trade arrives late, it inserts it 
    // strictly in the correct time order, updating pointers in O(1) time 
    // once the position is found.
    void logTransaction(string id, double amount, long long timestamp) {
        TransactionNode* newNode = new TransactionNode(id, amount, timestamp);

        // Case A: Ledger is empty
        if (head == nullptr) {
            head = tail = newNode;
            cout << "[SUCCESS] Initial transaction logged.\n";
            return;
        }

        // Case B: Standard high-frequency flow (append to the end) O(1) time
        // If the new transaction is newer than the last one on record
        if (timestamp >= tail->timestamp) {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
            cout << "[SUCCESS] Transaction appended at the tail (O(1)).\n";
            return;
        }

        // Case C: Delayed Packet arrived! Needs to be inserted chronologically
        // Traverse backwards from tail to find correct chronological spot
        TransactionNode* current = tail;
        while (current != nullptr && current->timestamp > timestamp) {
            current = current->prev;
        }

        // Sub-case C1: It is the oldest transaction ever (prepend to head) O(1)
        if (current == nullptr) {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
            cout << "[SUCCESS] Delayed transaction prepended to head.\n";
        } 
        // Sub-case C2: Insert somewhere in the middle O(N) traversal, O(1) insert
        else {
            newNode->next = current->next;
            newNode->prev = current;
            current->next->prev = newNode;
            current->next = newNode;
            cout << "[SUCCESS] Delayed transaction spliced into chronological order.\n";
        }
    }

    // Standard Forward Traversal
    void auditForward() {
        if (head == nullptr) {
            cout << YELLOW << "Ledger is empty." << RESET << "\n";
            return;
        }
        cout << CYAN << BOLD << "\n--- FORWARD AUDIT (Oldest to Newest) ---\n" << RESET;
        TransactionNode* current = head;
        double runningBalance = 0.0; // Added a rolling balance calculation!

        while (current != nullptr) {
            runningBalance += current->amount;
            string color = (current->amount >= 0) ? GREEN : RED;
            
            cout << "TXN: " << current->txnId 
                 << " | Time: " << current->timestamp 
                 << " | Amount: " << color << (current->amount > 0 ? "+" : "") << "$" << fixed << setprecision(2) << current->amount << RESET 
                 << " | Balance: $" << runningBalance << "\n";
            current = current->next;
        }
        cout << CYAN << "----------------------------------------\n" << RESET;
    }

    // INDUSTRY FLEX: Bidirectional Auditing using Tail pointer
    void auditBackward() {
        if (tail == nullptr) {
            cout << YELLOW << "Ledger is empty." << RESET << "\n";
            return;
        }
        cout << YELLOW << BOLD << "\n--- BACKWARD AUDIT (Newest to Oldest) ---\n" << RESET;
        TransactionNode* current = tail;
        while (current != nullptr) {
            string color = (current->amount >= 0) ? GREEN : RED;

            cout << "TXN: " << current->txnId 
                 << " | Time: " << current->timestamp 
                 << " | Amount: " << color << (current->amount > 0 ? "+" : "") << "$" << fixed << setprecision(2) << current->amount << RESET << "\n";
            current = current->prev;
        }
        cout << YELLOW << "----------------------------------------\n" << RESET;
    }

    // Standard Deletion (if a transaction fails settlement)
    void deleteTransaction(string id) {
        TransactionNode* current = head;
        while (current != nullptr) {
            if (current->txnId == id) {
                // Update previous node's pointer
                if (current->prev != nullptr) current->prev->next = current->next;
                else head = current->next; // We are deleting the head

                // Update next node's pointer
                if (current->next != nullptr) current->next->prev = current->prev;
                else tail = current->prev; // We are deleting the tail

                delete current;
                cout << RED << "[DELETED] Transaction " << id << " rolled back." << RESET << "\n";
                return;
            }
            current = current->next;
        }
        cout << YELLOW << "[ERROR] Transaction " << id << " not found." << RESET << "\n";
    }
};

// ---------------------------------------------------------
// 3. THE UI: Interactive CLI for the Viva Presentation
// ---------------------------------------------------------
int main() {
    ArbitrageLedger ledger;
    int choice;
    string id;
    double amount;
    long long timestamp;

    cout << CYAN << BOLD << "=================================================\n";
    cout << "  MACRO4X: HFT TRANSACTION ARBITRAGE LEDGER  \n";
    cout << "=================================================\n" << RESET;

    // Pre-load some data for immediate demonstration
    ledger.logTransaction("TXN-1001", 1500.50, 1633024800);
    ledger.logTransaction("TXN-1002", -500.00, 1633024900);
    ledger.logTransaction("TXN-1003", 200.75, 1633025000);

    do {
        cout << "\n[1] Log New Transaction\n";
        cout << "[2] Forward Audit (Standard)\n";
        cout << "[3] Backward Audit (HFT Rollback Mode)\n";
        cout << "[4] Delete/Rollback Transaction\n";
        cout << "[5] Exit System\n";
        cout << "Command: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter TXN ID (e.g. TXN-999): ";
                cin >> id;
                cout << "Enter Amount: ";
                cin >> amount;
                cout << "Enter Timestamp (e.g. 1633025100): ";
                cin >> timestamp;
                ledger.logTransaction(id, amount, timestamp);
                break;
            case 2:
                ledger.auditForward();
                break;
            case 3:
                ledger.auditBackward();
                break;
            case 4:
                cout << "Enter TXN ID to delete: ";
                cin >> id;
                ledger.deleteTransaction(id);
                break;
            case 5:
                cout << "System Shutting Down...\n";
                break;
            default:
                cout << "Invalid Command.\n";
        }
    } while (choice != 5);

    return 0;
}