#include "../include/benchmark.h"
#include "../include/HashTable.h"
#include "../include/OpenAddressingHashTable.h"
#include "../include/RobinHoodHashTable.h"
#include "../include/CuckooHashing.h"

#include <chrono>
#include <memory>
#include <random>
#include <unordered_set>

std::string typeName(TableType t) {
    switch (t) {
        case TableType::OpenAddressing: return "AdresowanieOtwarte";
        case TableType::RobinHood:      return "RobinHood";
        case TableType::Cuckoo:         return "Kukulka";
    }
    return "?";
}

std::string opName(Operation o) {
    return o == Operation::Insert ? "wstawianie" : "usuwanie";
}

std::string scenName(Scenario s) {
    switch (s) {
        case Scenario::Best:    return "optymistyczny";
        case Scenario::Average: return "sredni";
        case Scenario::Worst:   return "pesymistyczny";
    }
    return "?";
}

static std::unique_ptr<HashTable> makeTable(TableType t, int capacity) {
    switch (t) {
        case TableType::OpenAddressing: return std::make_unique<OpenAddressingHashTable>(capacity);
        case TableType::RobinHood:      return std::make_unique<RobinHoodHashTable>(capacity);
        case TableType::Cuckoo:         return std::make_unique<CuckooHashing>(capacity);
    }
    return nullptr;
}

struct Prepared {
    std::unique_ptr<HashTable> table;
    long long target;
};

static Prepared prepare(TableType type, Operation op, Scenario scen, int n, std::mt19937_64& rng) {
    int capacity = 2 * n + 1;
    std::uniform_int_distribution<long long> dist(0, 1000000000LL);
    Prepared p;
    p.table = makeTable(type, capacity);

    if (scen == Scenario::Best) {
        p.target = 7;
        if (op == Operation::Remove) p.table->insert(p.target, 1);
        return p;
    }

    if (scen == Scenario::Average) {
        std::unordered_set<long long> used;
        long long last = 0;
        while ((int)used.size() < n) {
            long long k = dist(rng);
            if (used.insert(k).second) {
                p.table->insert(k, 1);
                last = k;
            }
        }
        if (op == Operation::Insert) {
            long long k;
            do { k = dist(rng); } while (used.count(k));
            p.target = k;
        } else {
            p.target = last;
        }
        return p;
    }

    for (int i = 0; i < n; ++i) {
        p.table->insert(static_cast<long long>(i) * capacity, i);
    }
    if (op == Operation::Insert) {
        p.target = static_cast<long long>(n) * capacity;
    } else {
        p.target = 0;
    }
    return p;
}

std::vector<Result> runBenchmark(const std::vector<int>& sizes, int repeats) {
    std::vector<Result> results;
    const TableType types[] = { TableType::OpenAddressing, TableType::RobinHood, TableType::Cuckoo };
    const Operation ops[]   = { Operation::Insert, Operation::Remove };
    const Scenario scens[]  = { Scenario::Best, Scenario::Average, Scenario::Worst };

    std::mt19937_64 rng(123456789ULL);

    for (TableType type : types) {
        for (Operation op : ops) {
            for (Scenario scen : scens) {
                for (int n : sizes) {
                    double totalNs = 0.0;
                    double totalSteps = 0.0;
                    for (int r = 0; r < repeats; ++r) {
                        Prepared p = prepare(type, op, scen, n, rng);
                        HashTable* t = p.table.get();

                        auto start = std::chrono::high_resolution_clock::now();
                        if (op == Operation::Insert) t->insert(p.target, 999);
                        else                         t->remove(p.target);
                        auto end = std::chrono::high_resolution_clock::now();

                        std::chrono::duration<double, std::nano> dt = end - start;
                        totalNs += dt.count();
                        totalSteps += static_cast<double>(t->lastProbes);
                    }
                    Result res;
                    res.type = type; res.op = op; res.scen = scen; res.n = n;
                    res.avgTimeNs = totalNs / repeats;
                    res.avgSteps  = totalSteps / repeats;
                    results.push_back(res);
                }
            }
        }
    }
    return results;
}

static bool checkOne(std::unique_ptr<HashTable> t) {
    const int N = 1000;
    const int cap = 2 * N + 1;
    const long long SCATTER = 1000000000LL;
    for (int i = 0; i < N; ++i) t->insert(static_cast<long long>(i) * cap, i);
    for (int i = 0; i < N; ++i) t->insert(SCATTER + i, i);

    for (int i = 0; i < N; ++i)
        if (t->search(static_cast<long long>(i) * cap) != i) return false;
    for (int i = 0; i < N; ++i)
        if (t->search(SCATTER + i) != i) return false;

    for (int i = 0; i < N; i += 2) t->remove(static_cast<long long>(i) * cap);
    for (int i = 1; i < N; i += 2)
        if (t->search(static_cast<long long>(i) * cap) != i) return false;
    for (int i = 0; i < N; i += 2)
        if (t->search(static_cast<long long>(i) * cap) != -1) return false;
    for (int i = 0; i < N; ++i)
        if (t->search(SCATTER + i) != i) return false;

    return true;
}

bool selfTest() {
    return checkOne(std::make_unique<OpenAddressingHashTable>(8))
        && checkOne(std::make_unique<RobinHoodHashTable>(8))
        && checkOne(std::make_unique<CuckooHashing>(8));
}
