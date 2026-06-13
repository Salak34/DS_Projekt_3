#include "../include/OpenAddressingHashTable.h"

OpenAddressingHashTable::OpenAddressingHashTable(int size) {
    capacity = size > 1 ? size : 2;
    table.assign(capacity, Slot());
    count = 0;
}

int OpenAddressingHashTable::home(long long key) const {
    return static_cast<int>(((key % capacity) + capacity) % capacity);
}

void OpenAddressingHashTable::resize() {
    std::vector<Slot> old = std::move(table);
    capacity = capacity * 2 + 1;
    table.assign(capacity, Slot());
    count = 0;
    for (const Slot& s : old) {
        if (s.occupied) insert(s.key, s.value);
    }
}

void OpenAddressingHashTable::insert(long long key, int value) {
    if (count + 1 >= capacity) resize();

    int idx = home(key);
    long steps = 0;
    while (table[idx].occupied && table[idx].key != key) {
        idx = (idx + 1) % capacity;
        steps++;
    }
    if (!table[idx].occupied) count++;
    table[idx].key = key;
    table[idx].value = value;
    table[idx].occupied = true;
    lastProbes = steps;
}

int OpenAddressingHashTable::search(long long key) {
    int idx = home(key);
    long steps = 0;
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            lastProbes = steps;
            return table[idx].value;
        }
        idx = (idx + 1) % capacity;
        steps++;
        if (steps >= capacity) break;
    }
    lastProbes = steps;
    return -1;
}

void OpenAddressingHashTable::remove(long long key) {
    int idx = home(key);
    long steps = 0;
    while (table[idx].occupied && table[idx].key != key) {
        idx = (idx + 1) % capacity;
        steps++;
        if (steps >= capacity) { lastProbes = steps; return; }
    }
    if (!table[idx].occupied) { lastProbes = steps; return; }

    int i = idx;
    table[i].occupied = false;
    count--;
    int j = i;
    while (true) {
        j = (j + 1) % capacity;
        steps++;
        if (!table[j].occupied) break;
        int k = home(table[j].key);
        bool canMove = (i <= j) ? (k <= i || k > j) : (k <= i && k > j);
        if (canMove) {
            table[i] = table[j];
            table[j].occupied = false;
            i = j;
        }
    }
    lastProbes = steps;
}
