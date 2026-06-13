#include "../include/RobinHoodHashTable.h"
#include <utility>

RobinHoodHashTable::RobinHoodHashTable(int size) {
    capacity = size > 1 ? size : 2;
    table.assign(capacity, Entry());
    count = 0;
}

int RobinHoodHashTable::home(long long key) const {
    return static_cast<int>(((key % capacity) + capacity) % capacity);
}

void RobinHoodHashTable::resize() {
    std::vector<Entry> old = std::move(table);
    capacity = capacity * 2 + 1;
    table.assign(capacity, Entry());
    count = 0;
    for (const Entry& e : old) {
        if (!e.empty) insert(e.key, e.value);
    }
}

void RobinHoodHashTable::insert(long long key, int value) {
    if (count + 1 >= capacity) resize();

    int idx = home(key);
    int probe = 0;
    long steps = 0;

    while (!table[idx].empty) {
        if (table[idx].key == key) {
            table[idx].value = value;
            lastProbes = steps;
            return;
        }
        if (probe > table[idx].probe) {
            std::swap(key, table[idx].key);
            std::swap(value, table[idx].value);
            std::swap(probe, table[idx].probe);
        }
        idx = (idx + 1) % capacity;
        probe++;
        steps++;
    }

    table[idx] = Entry(key, value, probe, false);
    count++;
    lastProbes = steps;
}

int RobinHoodHashTable::search(long long key) {
    int idx = home(key);
    int probe = 0;
    long steps = 0;
    while (!table[idx].empty && probe <= table[idx].probe) {
        if (table[idx].key == key) {
            lastProbes = steps;
            return table[idx].value;
        }
        idx = (idx + 1) % capacity;
        probe++;
        steps++;
    }
    lastProbes = steps;
    return -1;
}

void RobinHoodHashTable::remove(long long key) {
    int idx = home(key);
    int probe = 0;
    long steps = 0;

    while (!table[idx].empty && probe <= table[idx].probe) {
        if (table[idx].key == key) {
            table[idx].empty = true;
            count--;
            int next = (idx + 1) % capacity;
            while (!table[next].empty && table[next].probe > 0) {
                table[idx] = table[next];
                table[idx].probe--;
                table[next].empty = true;
                idx = next;
                next = (idx + 1) % capacity;
                steps++;
            }
            lastProbes = steps;
            return;
        }
        idx = (idx + 1) % capacity;
        probe++;
        steps++;
    }
    lastProbes = steps;
}
