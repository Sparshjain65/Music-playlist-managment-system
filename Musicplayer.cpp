#include <iostream>
#include <queue>
#include <stack>
#include <map>
#include <random>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

// --------- Song Class ---------
class Song {
public:
    string title, artist;
    int duration; // seconds
    int rating;   // 1-5
    bool favorite;

    Song(string t, string a, int d)
        : title(t), artist(a), duration(d), rating(0), favorite(false) {}
};

// --------- Doubly Linked List Node ---------
class Node {
public:
    Song* data;
    Node* next;
    Node* prev;

    Node(Song* s) : data(s), next(nullptr), prev(nullptr) {}
};

// --------- Playlist Class ---------
class Playlist {
    Node* head;
    Node* tail;
    Node* current;
    queue<Node*> playbackQueue;
    stack<Node*> recentlyPlayed;

public:
    Playlist() : head(nullptr), tail(nullptr), current(nullptr) {}

    // ---------------- Add Song ----------------
    void addSong(string t, string a, int d) {
        Song* song = new Song(t, a, d);
        Node* node = new Node(song);
        if (!head) {
            head = tail = current = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        cout << "Added: " << t << endl;
    }

    // ---------------- Delete Song ----------------
    void deleteSong(string t) {
        Node* temp = head;
        while (temp && temp->data->title != t) temp = temp->next;
        if (!temp) {
            cout << "Song not found.\n";
            return;
        }
        if (temp == head) head = temp->next;
        if (temp == tail) tail = temp->prev;
        if (temp->prev) temp->prev->next = temp->next;
        if (temp->next) temp->next->prev = temp->prev;
        if (current == temp) current = head;
        delete temp->data;
        delete temp;
        cout << "Deleted: " << t << endl;
    }

    // ---------------- Display Playlist ----------------
    void display() {
        Node* temp = head;
        int i = 1;
        cout << "\n--- Playlist ---\n";
        while (temp) {
            cout << i++ << ". " << temp->data->title << " by " << temp->data->artist
                 << " (" << temp->data->duration << "s)";
            if (temp->data->favorite) cout << " [★]";
            if (temp->data->rating) cout << " [Rating: " << temp->data->rating << "]";
            cout << endl;
            temp = temp->next;
        }
        if (i == 1) cout << "(empty)\n";
    }

    // ---------------- Play Current ----------------
    void playCurrent() {
        if (current) {
            cout << "Now playing: " << current->data->title
                 << " by " << current->data->artist << endl;
            recentlyPlayed.push(current);
        } else {
            cout << "No song selected.\n";
        }
    }

    // ---------------- Next & Previous ----------------
    void next() {
        if (!current) {
            cout << "Playlist empty.\n";
            return;
        }
        current = current->next ? current->next : head;
        playCurrent();
    }

    void prev() {
        if (!current) {
            cout << "Playlist empty.\n";
            return;
        }
        current = current->prev ? current->prev : tail;
        playCurrent();
    }

    // ---------------- Shuffle Playlist ----------------
    void shuffle() {
        vector<Node*> nodes;
        for (Node* temp = head; temp; temp = temp->next) nodes.push_back(temp);

        if (nodes.size() < 2) {
            cout << "Not enough songs to shuffle.\n";
            return;
        }

        random_device rd;
        mt19937 g(rd());

        // Fisher-Yates shuffle
        for (size_t i = nodes.size() - 1; i > 0; --i) {
            uniform_int_distribution<size_t> dist(0, i);
            size_t j = dist(g);
            swap(nodes[i], nodes[j]);
        }

        // Rebuild linked list
        head = tail = nullptr;
        for (auto node : nodes) {
            node->next = nullptr;
            node->prev = tail;
            if (!head)
                head = node;
            else
                tail->next = node;
            tail = node;
        }
        current = head;
        cout << "Shuffled playlist!\n";
    }

    // ---------------- Sort By Title ----------------
    void sortByTitle() {
        vector<Node*> nodes;
        for (Node* temp = head; temp; temp = temp->next) nodes.push_back(temp);

        // Simple insertion sort by title
        for (size_t i = 1; i < nodes.size(); ++i) {
            Node* key = nodes[i];
            size_t j = i;
            while (j > 0 && nodes[j - 1]->data->title > key->data->title) {
                nodes[j] = nodes[j - 1];
                --j;
            }
            nodes[j] = key;
        }

        head = tail = nullptr;
        for (auto node : nodes) {
            node->next = nullptr;
            node->prev = tail;
            if (!head)
                head = node;
            else
                tail->next = node;
            tail = node;
        }
        current = head;
        cout << "Sorted by title.\n";
    }

    // ---------------- Search Song ----------------
    void searchByTitle(string keyword) {
        Node* temp = head;
        bool found = false;
        cout << "\nSearch Results for '" << keyword << "':\n";
        while (temp) {
            if (temp->data->title.find(keyword) != string::npos) {
                cout << temp->data->title << " by " << temp->data->artist << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No match found.\n";
    }

    // ---------------- Favorites & Ratings ----------------
    void markFavorite(string t) {
        Node* temp = head;
        while (temp && temp->data->title != t) temp = temp->next;
        if (!temp) {
            cout << "Song not found.\n";
            return;
        }
        temp->data->favorite = true;
        cout << "Marked as favorite: " << t << endl;
    }

    void rateSong(string t, int r) {
        Node* temp = head;
        while (temp && temp->data->title != t) temp = temp->next;
        if (!temp) {
            cout << "Song not found.\n";
            return;
        }
        temp->data->rating = r;
        cout << "Rated " << t << " as " << r << "/5\n";
    }

    // ---------------- Queue & History ----------------
    void addToQueue(string t) {
        Node* temp = head;
        while (temp && temp->data->title != t) temp = temp->next;
        if (!temp) {
            cout << "Song not found.\n";
            return;
        }
        playbackQueue.push(temp);
        cout << "Added to queue: " << t << endl;
    }

    void playNextFromQueue() {
        if (playbackQueue.empty()) {
            cout << "Queue empty.\n";
            return;
        }
        current = playbackQueue.front();
        playbackQueue.pop();
        playCurrent();
    }

    void showPlaybackHistory() {
        stack<Node*> temp = recentlyPlayed;
        cout << "\n--- Recently Played ---\n";
        int i = 1;
        while (!temp.empty()) {
            Node* n = temp.top();
            temp.pop();
            cout << i++ << ". " << n->data->title << " by " << n->data->artist << endl;
        }
        if (i == 1) cout << "(empty)\n";
    }

    // ---------------- File Operations ----------------
    void saveToFile(string filename) {
        ofstream file(filename);
        for (Node* temp = head; temp; temp = temp->next) {
            file << temp->data->title << "," << temp->data->artist << ","
                 << temp->data->duration << "," << temp->data->rating << ","
                 << temp->data->favorite << "\n";
        }
        file.close();
        cout << "Playlist saved to " << filename << endl;
    }

    void loadFromFile(string filename) {
        ifstream file(filename);
        string line, t, a, dur, rating, fav;
        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, t, ',');
            getline(ss, a, ',');
            getline(ss, dur, ',');
            getline(ss, rating, ',');
            getline(ss, fav, ',');
            addSong(t, a, stoi(dur));
            if (rating != "0") rateSong(t, stoi(rating));
            if (fav == "1") markFavorite(t);
        }
        file.close();
        cout << "Loaded playlist from " << filename << endl;
    }

    // ---------------- Destructor ----------------
    ~Playlist() {
        Node* temp = head;
        while (temp) {
            Node* next = temp->next;
            delete temp->data;
            delete temp;
            temp = next;
        }
        while (!playbackQueue.empty()) playbackQueue.pop();
        while (!recentlyPlayed.empty()) recentlyPlayed.pop();
    }
};

// --------- Playlist Manager ---------
class PlaylistManager {
    map<string, Playlist*> playlists;
    Playlist* current;

public:
    PlaylistManager() : current(nullptr) {}

    ~PlaylistManager() {
        for (auto& pair : playlists) delete pair.second;
    }

    void createPlaylist(string name) {
        if (playlists.count(name)) {
            cout << "Already exists.\n";
            return;
        }
        playlists[name] = new Playlist();
        current = playlists[name];
        cout << "Created playlist " << name << endl;
    }

    void selectPlaylist(string name) {
        if (!playlists.count(name)) {
            cout << "Not found.\n";
            return;
        }
        current = playlists[name];
        cout << "Selected: " << name << endl;
    }

    void deletePlaylist(string name) {
        if (!playlists.count(name)) {
            cout << "Not found.\n";
            return;
        }
        delete playlists[name];
        playlists.erase(name);
        cout << "Deleted playlist: " << name << endl;
        if (playlists.empty()) current = nullptr;
    }

    void listPlaylists() {
        cout << "--- Playlists ---\n";
        int i = 1;
        for (const auto& pair : playlists) cout << i++ << ". " << pair.first << endl;
        if (i == 1) cout << "(none)\n";
    }

    Playlist* getCurrent() { return current; }
};

// --------- Main Menu ---------
int main() {
    PlaylistManager manager;
    string cmd, name, title, artist;
    int duration, num;
    while (true) {
        cout << "\nOptions:\n"
             << "1. Create playlist\n2. Select playlist\n3. Delete playlist\n4. List playlists\n"
             << "5. Add song\n6. Delete song\n7. Display playlist\n8. Play current\n9. Next\n10. Prev\n"
             << "11. Shuffle\n12. Sort by title\n13. Search title\n14. Mark fav\n15. Rate song\n"
             << "16. Add to queue\n17. Play from queue\n18. Recently played\n19. Save to file\n20. Load from file\n0. Exit\n";
        cout << "Enter option: ";
        cin >> cmd;
        cin.ignore();

        if (cmd == "1") {
            cout << "Playlist name: ";
            getline(cin, name);
            manager.createPlaylist(name);
        } else if (cmd == "2") {
            cout << "Playlist name: ";
            getline(cin, name);
            manager.selectPlaylist(name);
        } else if (cmd == "3") {
            cout << "Playlist name: ";
            getline(cin, name);
            manager.deletePlaylist(name);
        } else if (cmd == "4") {
            manager.listPlaylists();
        } else if (!manager.getCurrent()) {
            cout << "No playlist selected.\n";
        } else if (cmd == "5") {
            cout << "Song title: ";
            getline(cin, title);
            cout << "Artist: ";
            getline(cin, artist);
            cout << "Duration (s): ";
            cin >> duration;
            cin.ignore();
            manager.getCurrent()->addSong(title, artist, duration);
        } else if (cmd == "6") {
            cout << "Song title: ";
            getline(cin, title);
            manager.getCurrent()->deleteSong(title);
        } else if (cmd == "7") {
            manager.getCurrent()->display();
        } else if (cmd == "8") {
            manager.getCurrent()->playCurrent();
        } else if (cmd == "9") {
            manager.getCurrent()->next();
        } else if (cmd == "10") {
            manager.getCurrent()->prev();
        } else if (cmd == "11") {
            manager.getCurrent()->shuffle();
        } else if (cmd == "12") {
            manager.getCurrent()->sortByTitle();
        } else if (cmd == "13") {
            cout << "Keyword: ";
            getline(cin, title);
            manager.getCurrent()->searchByTitle(title);
        } else if (cmd == "14") {
            cout << "Song title: ";
            getline(cin, title);
            manager.getCurrent()->markFavorite(title);
        } else if (cmd == "15") {
            cout << "Song title: ";
            getline(cin, title);
            cout << "Rating (1-5): ";
            cin >> num;
            cin.ignore();
            manager.getCurrent()->rateSong(title, num);
        } else if (cmd == "16") {
            cout << "Song title: ";
            getline(cin, title);
            manager.getCurrent()->addToQueue(title);
        } else if (cmd == "17") {
            manager.getCurrent()->playNextFromQueue();
        } else if (cmd == "18") {
            manager.getCurrent()->showPlaybackHistory();
        } else if (cmd == "19") {
            cout << "Filename: ";
            getline(cin, name);
            manager.getCurrent()->saveToFile(name);
        } else if (cmd == "20") {
            cout << "Filename: ";
            getline(cin, name);
            manager.getCurrent()->loadFromFile(name);
        } else if (cmd == "0") {
            break;
        } else {
            cout << "Invalid option.\n";
        }
    }
    cout << "Goodbye!" << endl;
    return 0;
}
