#ifndef OPENADDRESSINGHASHTABLE_H
#define OPENADDRESSINGHASHTABLE_H

#include <vector>
#include "HashTable.h"

class OpenAddressingHashTable : public HashTable {
private:
    struct Slot {
        long long key;
        int value;
        bool occupied;
        Slot() : key(-1), value(0), occupied(false) {}
    };

    std::vector<Slot> table;
    int capacity;
    int count;

    int home(long long key) const;
    void resize();

public:
    explicit OpenAddressingHashTable(int size);
    void insert(long long key, int value) override;
    int  search(long long key) override;
    void remove(long long key) override;
};

#endif
