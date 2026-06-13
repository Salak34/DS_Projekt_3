#ifndef ROBINHOODHASHTABLE_H
#define ROBINHOODHASHTABLE_H

#include <vector>
#include "HashTable.h"

class RobinHoodHashTable : public HashTable {
private:
    struct Entry {
        long long key;
        int value;
        int probe;
        bool empty;
        Entry() : key(-1), value(0), probe(0), empty(true) {}
        Entry(long long k, int v, int p, bool e) : key(k), value(v), probe(p), empty(e) {}
    };

    std::vector<Entry> table;
    int capacity;
    int count;

    int home(long long key) const;
    void resize();

public:
    explicit RobinHoodHashTable(int size);
    void insert(long long key, int value) override;
    int  search(long long key) override;
    void remove(long long key) override;
};

#endif
