#include <iostream>
#include <string>
#include <limits>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

// Windows-only Quran Audio Player using MCI.
// Audio files are selected by entering their local paths.

class SongNode {
public:
    string title;
    string filePath;
    SongNode* next;
    SongNode* prev;

    SongNode(const string& t, const string& p)
        : title(t), filePath(p), next(nullptr), prev(nullptr) {}
};

class Playlist {
private:
    SongNode* head;
    SongNode* tail;
    SongNode* current;

    void closeCurrent() {
        mciSendStringA("close audioPlayer", nullptr, 0, nullptr);
    }

public:
    string name;

    explicit Playlist(const string& playlistName)
        : head(nullptr), tail(nullptr), current(nullptr), name(playlistName) {}

    ~Playlist() {
        stop();
        SongNode* node = head;
        while (node) {
            SongNode* nextNode = node->next;
            delete node;
            node = nextNode;
        }
    }

    bool empty() const { return head == nullptr; }

    void addSong(const string& title, const string& path) {
        SongNode* node = new SongNode(title, path);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        cout << "Song added successfully.\n";
    }

    bool deleteSong(int position) {
        if (position < 1) return false;
        SongNode* node = head;
        for (int i = 1; node && i < position; ++i) node = node->next;
        if (!node) return false;

        if (node == current) stop();
        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
        return true;
    }

    void displaySongs() const {
        if (empty()) {
            cout << "This playlist is empty.\n";
            return;
        }
        int index = 1;
        for (SongNode* node = head; node; node = node->next) {
            cout << index++ << ". " << node->title << '\n';
        }
    }

    void playAt(int position) {
        if (position < 1) {
            cout << "Invalid song number.\n";
            return;
        }
        SongNode* node = head;
        for (int i = 1; node && i < position; ++i) node = node->next;
        if (!node) {
            cout << "Song not found.\n";
            return;
        }

        stop();
        current = node;
        string command = "open \"" + current->filePath + "\" type mpegvideo alias audioPlayer";
        MCIERROR error = mciSendStringA(command.c_str(), nullptr, 0, nullptr);
        if (error != 0) {
            char message[256] = {};
            mciGetErrorStringA(error, message, sizeof(message));
            cout << "Could not open audio file: " << message << '\n';
            current = nullptr;
            return;
        }

        error = mciSendStringA("play audioPlayer", nullptr, 0, nullptr);
        if (error != 0) {
            char message[256] = {};
            mciGetErrorStringA(error, message, sizeof(message));
            cout << "Playback error: " << message << '\n';
            closeCurrent();
            current = nullptr;
            return;
        }
        cout << "Now playing: " << current->title << '\n';
    }

    void pause() {
        if (current) {
            mciSendStringA("pause audioPlayer", nullptr, 0, nullptr);
            cout << "Playback paused.\n";
        } else cout << "No song is currently selected.\n";
    }

    void resume() {
        if (current) {
            mciSendStringA("resume audioPlayer", nullptr, 0, nullptr);
            cout << "Playback resumed.\n";
        } else cout << "No song is currently selected.\n";
    }

    void stop() {
        if (current) {
            mciSendStringA("stop audioPlayer", nullptr, 0, nullptr);
            closeCurrent();
            current = nullptr;
        }
    }

    void next() {
        if (current && current->next) playAt(indexOf(current->next));
        else if (head) playAt(1);
        else cout << "Playlist is empty.\n";
    }

    void previous() {
        if (current && current->prev) playAt(indexOf(current->prev));
        else if (head) playAt(1);
        else cout << "Playlist is empty.\n";
    }

    void searchAndPlay(const string& query) {
        int index = 1;
        for (SongNode* node = head; node; node = node->next, ++index) {
            if (node->title.find(query) != string::npos) {
                playAt(index);
                return;
            }
        }
        cout << "No matching song found.\n";
    }

    int indexOf(SongNode* target) const {
        int index = 1;
        for (SongNode* node = head; node; node = node->next, ++index)
            if (node == target) return index;
        return -1;
    }
};

class PlaylistNode {
public:
    Playlist* playlist;
    PlaylistNode* next;
    PlaylistNode* prev;

    explicit PlaylistNode(const string& name)
        : playlist(new Playlist(name)), next(nullptr), prev(nullptr) {}

    ~PlaylistNode() { delete playlist; }
};

class AudioPlayer {
private:
    PlaylistNode* head;
    PlaylistNode* tail;

public:
    AudioPlayer() : head(nullptr), tail(nullptr) {}

    ~AudioPlayer() {
        PlaylistNode* node = head;
        while (node) {
            PlaylistNode* nextNode = node->next;
            delete node;
            node = nextNode;
        }
    }

    void addPlaylist(const string& name) {
        PlaylistNode* node = new PlaylistNode(name);
        if (!head) head = tail = node;
        else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        cout << "Playlist created.\n";
    }

    PlaylistNode* findPlaylist(int position) const {
        if (position < 1) return nullptr;
        PlaylistNode* node = head;
        for (int i = 1; node && i < position; ++i) node = node->next;
        return node;
    }

    bool deletePlaylist(int position) {
        PlaylistNode* node = findPlaylist(position);
        if (!node) return false;

        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
        return true;
    }

    void displayPlaylists() const {
        if (!head) {
            cout << "No playlists available.\n";
            return;
        }
        int index = 1;
        for (PlaylistNode* node = head; node; node = node->next)
            cout << index++ << ". " << node->playlist->name << '\n';
    }

    void run() {
        int choice = 0;
        while (true) {
            cout << "\n========== AUDIO PLAYER ==========\n"
                 << "1. Create playlist\n2. Display playlists\n"
                 << "3. Open playlist\n4. Delete playlist\n0. Exit\n"
                 << "Choose: ";
            if (!(cin >> choice)) break;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 0) break;
            if (choice == 1) {
                string name;
                cout << "Playlist name: ";
                getline(cin, name);
                if (!name.empty()) addPlaylist(name);
            } else if (choice == 2) {
                displayPlaylists();
            } else if (choice == 3) {
                displayPlaylists();
                int number;
                cout << "Playlist number: ";
                if (!(cin >> number)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                PlaylistNode* node = findPlaylist(number);
                if (node) playlistMenu(*node->playlist);
                else cout << "Invalid playlist number.\n";
            } else if (choice == 4) {
                displayPlaylists();
                int number;
                cout << "Playlist number to delete: ";
                if (!(cin >> number)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << (deletePlaylist(number) ? "Playlist deleted.\n" : "Playlist not found.\n");
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }

    void playlistMenu(Playlist& playlist) {
        int choice = 0;
        while (true) {
            cout << "\n--- " << playlist.name << " ---\n"
                 << "1. Add song\n2. Display songs\n3. Play song by number\n"
                 << "4. Search and play\n5. Delete song\n6. Pause\n"
                 << "7. Resume\n8. Stop\n9. Next\n10. Previous\n0. Back\nChoose: ";
            if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 0) { playlist.stop(); return; }
            if (choice == 1) {
                string title, path;
                cout << "Song title: "; getline(cin, title);
                cout << "Full audio file path: "; getline(cin, path);
                if (!title.empty() && !path.empty()) playlist.addSong(title, path);
            } else if (choice == 2) playlist.displaySongs();
            else if (choice == 3 || choice == 5) {
                playlist.displaySongs();
                int number;
                cout << "Song number: ";
                if (!(cin >> number)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (choice == 3) playlist.playAt(number);
                else cout << (playlist.deleteSong(number) ? "Song deleted.\n" : "Song not found.\n");
            } else if (choice == 4) {
                string query;
                cout << "Search title: "; getline(cin, query);
                playlist.searchAndPlay(query);
            } else if (choice == 6) playlist.pause();
            else if (choice == 7) playlist.resume();
            else if (choice == 8) playlist.stop();
            else if (choice == 9) playlist.next();
            else if (choice == 10) playlist.previous();
            else cout << "Invalid choice.\n";
        }
    }
};

int main() {
    AudioPlayer player;
    player.addPlaylist("Al_Munshawy");
    player.addPlaylist("Maher_Al_Muaiqly");
    player.addPlaylist("Yaser_Al_Dosary");

    cout << "Welcome to Audio Player.\n"
         << "Add your own audio file paths inside each playlist.\n";
    player.run();
    cout << "Goodbye!\n";
    return 0;
}
