#include <iostream>
#include <string>

using namespace std;

struct Song {
    int id;
    string title;
    string artist;
    int playCount = 0;
    Song* next = nullptr;
    Song* prev = nullptr;
};

// Global Pointer fitur Now Playing 
Song* currentPlaying = nullptr;

namespace SpotifySystem {
    //Mencari berdasarkan ID
    Song* findSong(Song* head, int id) {
        while (head) {
            if (head->id == id) return head;
            head = head->next;
        }
        return nullptr;
    }

    //Mencari berdasarkan Judul
    Song* findSong(Song* head, string title) {
        while (head) {
            if (head->title == title) return head;
            head = head->next;
        }
        return nullptr;
    }

    struct HistoryStack {
        struct StackNode { 
            Song* data; 
            StackNode* next; 
        };
        StackNode* top = nullptr;

        void push(Song* s) {
            if (!s) return;
            top = new StackNode{s, top};
        }

        Song* pop() {
            if (!top) return nullptr;
            StackNode* temp = top;
            Song* target = temp->data;
            top = top->next;
            delete temp;
            return target;
        }

        void display() {
            cout << "\n--- RIWAYAT PUTAR ---\n";
            if (!top) cout << "(Kosong)\n";
            for (StackNode* t = top; t; t = t->next) 
                cout << "<- " << t->data->title << endl;
        }
    };

    struct MusicQueue {
        struct QueueNode { 
            Song* data; 
            QueueNode* next; 
        };
        QueueNode *front = nullptr, *rear = nullptr;

        void enqueue(Song* s) {
            if (!s) return;
            QueueNode* newNode = new QueueNode{s, nullptr};
            if (!rear) front = rear = newNode;
            else { rear->next = newNode; rear = newNode; }
        }

        Song* dequeue() {
            if (!front) return nullptr;
            QueueNode* temp = front;
            Song* target = temp->data;
            front = front->next;
            if (!front) rear = nullptr;
            delete temp; // Mencegah memory leak
            return target;
        }
    };

    struct CircularPlaylist {
        struct CircNode { 
            Song* data; 
            CircNode* next; 
        };
        CircNode* head = nullptr;

        void add(Song* s) {
            if (!s) return;
            CircNode* newNode = new CircNode{s, nullptr};
            if (!head) { 
                head = newNode; 
                head->next = head; 
            } else {
                CircNode* temp = head;
                while (temp->next != head) temp = temp->next;
                temp->next = newNode; 
                newNode->next = head;
            }
        }
    };
}

inline void showHeader(string theme = "Dark Mode") {
    cout << "\n=================================" << endl;
    cout << "   SounDraxx Player [" << theme << "]" << endl;
    if (currentPlaying) 
        cout << "   NOW PLAYING: " << currentPlaying->title << " - " << currentPlaying->artist << endl;
    else 
        cout << "   NOW PLAYING: (Belum ada lagu)" << endl;
    cout << "=================================" << endl;
}

// Menerima pointer
void executeForEach(Song* head, void(*func)(Song*)) {
    while (head) { 
        func(head); 
        head = head->next; 
    }
}

// Fungsi yang akan di-passing ke Callback
void printDetail(Song* s) {
    cout << "[" << s->id << "] " << s->title << " (" << s->playCount << " plays)\n";
}

void addSong(Song*& head, int id, string t, string a) {
    Song* newNode = new Song{id, t, a};
    if (!head) head = newNode;
    else {
        Song* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode; 
        newNode->prev = temp;
    }
}

void cleanupLibrary(Song* head) {
    while (head) {
        Song* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    using namespace SpotifySystem;
    
    Song* library = nullptr;
    HistoryStack history;
    MusicQueue queue;
    CircularPlaylist loop;

    // Data Dummy
    addSong(library, 1, "Cruel Summer", "Taylor Swift");
    addSong(library, 2, "God's Plan", "Drake");
    addSong(library, 3, "Everyone Adores You", "Matt Maltese");
    addSong(library, 4, "TBH", "PartyNextDoor");
    addSong(library, 5, "Hold Me Down", "Daniel Caesar");

    int choice, id;
    string searchTitle;

    while (true) {
        showHeader(); 
        cout << "1. Library\n2. Cari & Masukkan Queue\n3. Play Next\n4. History\n5. Undo (Kembali ke lagu sblmnya)\n0. Exit\nPilih: ";
        cin >> choice;

        if (choice == 0) break;
        switch (choice) {
            case 1:
                cout << "\n--- DAFTAR LAGU ---\n";
                // Eksekusi Callback Function
                executeForEach(library, printDetail);
                break;
            case 2:
                cout << "Cari berdasarkan [1] ID atau [2] Judul? ";
                int searchType; cin >> searchType; cin.ignore();
                
                Song* foundSong;
                if (searchType == 1) {
                    cout << "ID Lagu: "; cin >> id;
                    foundSong = findSong(library, id); 
                } else if (searchType == 2) {
                    cout << "Judul Lagu (Exact): "; getline(cin, searchTitle);
                    foundSong = findSong(library, searchTitle); 
                } else {
                    cout << ">> Tipe Pencarian tidak ditemukan.\n";
                    break;;
                }

                if (foundSong) {
                    queue.enqueue(foundSong);
                    cout << ">> '" << foundSong->title << "' berhasil masuk antrean.\n";
                } else {
                    cout << ">> Lagu tidak ditemukan.\n";
                }
                break;
            case 3:
                if (currentPlaying) history.push(currentPlaying); 
                
                currentPlaying = queue.dequeue(); 
                
                if (currentPlaying) {
                    currentPlaying->playCount++;
                } else {
                    cout << "Antrean habis!\n";
                }
                break;
            case 4:
                history.display();
                break;
            case 5:
                Song* lastPlayed = history.pop();
                if (lastPlayed) {
                    currentPlaying = lastPlayed;
                    cout << "<< UNDO: Kembali memutar '" << currentPlaying->title << "'\n";
                } else {
                    cout << "<< Riwayat kosong. Tidak bisa Undo.\n";
                }
                break;
        }
    }

    // Bersihkan sisa memori sebelum exit
    cleanupLibrary(library);
    cout << "\nMemori berhasil dibersihkan. Program dihentikan.\n";
    
    return 0;
}