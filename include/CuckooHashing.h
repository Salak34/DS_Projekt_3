#ifndef CUCKOOHASHING_H
#define CUCKOOHASHING_H

#include <vector>
#include "HashTable.h"

class CuckooHashing : public HashTable {
private:
    struct Entry {
        long long key;
        int value;
        bool empty;
        Entry() : key(-1), value(0), empty(true) {}
        Entry(long long k, int v, bool e) : key(k), value(v), empty(e) {}
    };

    std::vector<Entry> table1;
    std::vector<Entry> table2;
    int capacity;
    int count;

    int h1(long long key) const;
    int h2(long long key) const;
    void rehash();

public:
    explicit CuckooHashing(int size);
    void insert(long long key, int value) override;
    int  search(long long key) override;
    void remove(long long key) override;
};

#endif
