#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>

enum class TableType { OpenAddressing, RobinHood, Cuckoo };

enum class Operation { Insert, Remove };

enum class Scenario { Best, Average, Worst };

struct Result {
    TableType type;
    Operation op;
    Scenario scen;
    int n;
    double avgTimeNs;
    double avgSteps;
};

std::string typeName(TableType t);
std::string opName(Operation o);
std::string scenName(Scenario s);

std::vector<Result> runBenchmark(const std::vector<int>& sizes, int repeats);

bool selfTest();

#endif
