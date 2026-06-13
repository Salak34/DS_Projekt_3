#include "../include/CuckooHashing.h"
#include <utility>

CuckooHashing::CuckooHashing(int size) {
    capacity = size > 1 ? size : 2;
    table1.assign(capacity, Entry());
    table2.assign(capacity, Entry());
    count = 0;
}

int CuckooHashing::h1(long long key) const {
    return static_cast<int>(((key % capacity) + capacity) % capacity);
}

int CuckooHashing::h2(long long key) const {
    unsigned long long x = static_cast<unsigned long long>(key);
    x *= 11400714819323198485ULL;
    return static_cast<int>((x >> 32) % capacity);
}

void CuckooHashing::rehash() {
    std::vector<Entry> old1 = std::move(table1);
    std::vector<Entry> old2 = std::move(table2);
    capacity = capacity * 2 + 1;
    table1.assign(capacity, Entry());
    table2.assign(capacity, Entry());
    count = 0;
    for (const Entry& e : old1) if (!e.empty) insert(e.key, e.value);
    for (const Entry& e : old2) if (!e.empty) insert(e.key, e.value);
}

void CuckooHashing::insert(long long key, int value) {
    int a = h1(key);
    if (!table1[a].empty && table1[a].key == key) { table1[a].value = value; lastProbes = 1; return; }
    int b = h2(key);
    if (!table2[b].empty && table2[b].key == key) { table2[b].value = value; lastProbes = 2; return; }

    long steps = 0;
    int maxLoops = capacity;
    for (int loop = 0; loop < maxLoops; ++loop) {
        int i1 = h1(key);
        if (table1[i1].empty) { table1[i1] = Entry(key, value, false); count++; lastProbes = steps; return; }
        std::swap(key, table1[i1].key);
        std::swap(value, table1[i1].value);
        steps++;

        int i2 = h2(key);
        if (table2[i2].empty) { table2[i2] = Entry(key, value, false); count++; lastProbes = steps; return; }
        std::swap(key, table2[i2].key);
        std::swap(value, table2[i2].value);
        steps++;
    }

    rehash();
    long pre = steps;
    insert(key, value);
    lastProbes += pre;
}

int CuckooHashing::search(long long key) {
    int i1 = h1(key);
    if (!table1[i1].empty && table1[i1].key == key) { lastProbes = 1; return table1[i1].value; }
    int i2 = h2(key);
    if (!table2[i2].empty && table2[i2].key == key) { lastProbes = 2; return table2[i2].value; }
    lastProbes = 2;
    return -1;
}

void CuckooHashing::remove(long long key) {
    int i1 = h1(key);
    if (!table1[i1].empty && table1[i1].key == key) { table1[i1] = Entry(); count--; lastProbes = 1; return; }
    int i2 = h2(key);
    if (!table2[i2].empty && table2[i2].key == key) { table2[i2] = Entry(); count--; lastProbes = 2; return; }
    lastProbes = 2;
}
