#include "../include/benchmark.h"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

int main() {
    std::cout << "Test poprawnosci implementacji... ";
    if (!selfTest()) {
        std::cout << "BLAD - implementacja jest niepoprawna." << std::endl;
        return 1;
    }
    std::cout << "OK" << std::endl << std::endl;

    std::vector<int> sizes = { 1000, 2000, 4000, 8000, 16000 };
    int repeats = 25;

    std::cout << "Badanie (" << repeats << " powtorzen na punkt pomiarowy)..." << std::endl;
    std::vector<Result> results = runBenchmark(sizes, repeats);

    std::cout << "\n"
              << std::left
              << std::setw(20) << "tablica"
              << std::setw(12) << "operacja"
              << std::setw(15) << "przypadek"
              << std::right
              << std::setw(8)  << "n"
              << std::setw(14) << "czas[ns]"
              << std::setw(12) << "kroki"
              << std::endl;
    std::cout << std::string(81, '-') << std::endl;

    for (const Result& r : results) {
        std::cout << std::left
                  << std::setw(20) << typeName(r.type)
                  << std::setw(12) << opName(r.op)
                  << std::setw(15) << scenName(r.scen)
                  << std::right
                  << std::setw(8)  << r.n
                  << std::setw(14) << std::fixed << std::setprecision(1) << r.avgTimeNs
                  << std::setw(12) << std::fixed << std::setprecision(2) << r.avgSteps
                  << std::endl;
    }

    std::ofstream csv("wyniki.csv");
    if (csv) {
        csv << "tablica;operacja;przypadek;n;sredni_czas_ns;srednia_liczba_krokow\n";
        for (const Result& r : results) {
            csv << typeName(r.type) << ';'
                << opName(r.op) << ';'
                << scenName(r.scen) << ';'
                << r.n << ';'
                << std::fixed << std::setprecision(1) << r.avgTimeNs << ';'
                << std::fixed << std::setprecision(2) << r.avgSteps << '\n';
        }
        std::cout << "\nWyniki zapisano do pliku wyniki.csv" << std::endl;
    } else {
        std::cout << "\nNie udalo sie zapisac pliku wyniki.csv" << std::endl;
    }

    return 0;
}
