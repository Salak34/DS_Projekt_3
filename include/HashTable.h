#ifndef HASHTABLE_H
#define HASHTABLE_H

class HashTable {
public:
    long lastProbes = 0;

    virtual void insert(long long key, int value) = 0;
    virtual int  search(long long key) = 0;
    virtual void remove(long long key) = 0;
    virtual ~HashTable() = default;
};

#endif
