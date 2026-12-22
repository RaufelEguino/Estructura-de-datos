class SongNode {
    constructor(id, title, artist) {
        this.id = id;
        this.title = title;
        this.artist = artist;
        this.next = null;
        this.prev = null;
    }
}

class MusicPlaylist {
    constructor() {
        this.current = null;
        this.size = 0;
    }

    addSong(id, title, artist) {
        const newNode = new SongNode(id, title, artist);
        if (!this.current) {
            this.current = newNode;
            newNode.next = newNode;
            newNode.prev = newNode;
        } else {
            const tail = this.current.prev;
            tail.next = newNode;
            newNode.prev = tail;
            newNode.next = this.current;
            this.current.prev = newNode;
        }
        this.size++;
    }

    nextSong() {
        if (!this.current) return null;
        this.current = this.current.next;
        return this.current;
    }

    prevSong() {
        if (!this.current) return null;
        this.current = this.current.prev;
        return this.current;
    }

    removeCurrentSong() {
        if (!this.current) return null;

        if (this.size === 1) {
            const removed = this.current;
            this.current = null;
            this.size = 0;
            return removed;
        }

        const toRemove = this.current;
        const prevNode = toRemove.prev;
        const nextNode = toRemove.next;

        prevNode.next = nextNode;
        nextNode.prev = prevNode;

        this.current = nextNode;
        this.size--;

        return toRemove;
    }

    getCurrentSong() {
        return this.current;
    }
}

const playlist = new MusicPlaylist();
playlist.addSong(1, "Song A", "Artist 1");
playlist.addSong(2, "Song B", "Artist 2");
playlist.addSong(3, "Song C", "Artist 3");

console.log("Reproduciendo:", playlist.getCurrentSong().title);
playlist.nextSong();
console.log("Siguiente:", playlist.getCurrentSong().title);

console.log("Eliminando:", playlist.removeCurrentSong().title);
console.log("Nueva actual:", playlist.getCurrentSong().title); 