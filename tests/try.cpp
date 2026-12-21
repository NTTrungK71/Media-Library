#include <iostream>
#include "Inventory.h"
#include "Book.h"
#include "DVD.h"
#include "AudioTrack.h"

int main() {
    Inventory inv;
    inv.add(std::make_unique<Book>(1, "Clean Code", "Robert Martin", "111"));
    inv.add(std::make_unique<DVD>(2, "Inception", 148, "PG-13"));
    inv.add(std::make_unique<AudioTrack>(3, "Yesterday", "The Beatles", 125));

    std::cout << inv.search("INCEPTION").size() << inv.search("beatles").size()
              << inv.search("").size() << inv.search("zzz").size() << inv.search("e").size() << '\n';
    std::cout << inv.checkOut(1) << inv.checkOut(1) << inv.checkOut(99) << '\n';
    std::cout << inv.checkIn(1) << inv.checkIn(1) << inv.checkIn(99) << '\n';
    inv.checkOut(2);
    for (const MediaItem* p : inv.search("in")) std::cout << *p << '\n';
}
