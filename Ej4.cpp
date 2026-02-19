#include <iostream>
#include <vector>
#include <string>
#include <memory>

// Interfaz del Iterador
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() = 0;
    virtual std::string next() = 0;
};

// Colección: Lista de Reproducción de Sebastian
class Playlist {
    std::vector<std::string> songs = {
        "1. Singleton - Thread Safe",
        "2. Observer - Stock Market",
        "3. Composite - File System",
        "4. Iterator - Graph/List"
    };
public:
    // Iterador Concreto
    class PlaylistIterator : public Iterator {
        Playlist& playlist;
        int position = 0;
    public:
        PlaylistIterator(Playlist& p) : playlist(p) {}
        bool hasNext() override { return position < playlist.songs.size(); }
        std::string next() override { return playlist.songs[position++]; }
    };

    std::unique_ptr<Iterator> createIterator() {
        return std::make_unique<PlaylistIterator>(*this);
    }
};

int main() {
    Playlist myPlaylist;
    auto it = myPlaylist.createIterator();

    std::cout << "--- Tarea 5: Recorriendo Patrones con Iterator ---" << std::endl;
    while (it->hasNext()) {
        std::cout << ">> " << it->next() << std::endl;
    }
    std::cout << "------------------------------------------------" << std::endl;

    return 0;
}