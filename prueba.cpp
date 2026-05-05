#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;
using namespace std::chrono;

struct Edge { int u, v; };

// Fuerza Bruta: O(2^n * m)
bool is_cover(const vector<Edge>& edges, int mask) {
    for (const auto& e : edges) {
        if (!((mask >> e.u) & 1) && !((mask >> e.v) & 1)) return false;
    }
    return true;
}

int brute_force_vc(int n, const vector<Edge>& edges) {
    int min_size = n;
    for (int i = 0; i < (1 << n); ++i) {
        if (is_cover(edges, i)) {
            int count = __builtin_popcount(i);
            if (count < min_size) min_size = count;
        }
    }
    return min_size;
}

// Heurística Greedy: O(m * log n)
int greedy_vc(int n, vector<Edge> edges) {
    int count = 0;
    while (!edges.empty()) {
        vector<int> degree(n, 0);
        for (const auto& e : edges) { degree[e.u]++; degree[e.v]++; }
        int best_node = 0;
        for (int i = 1; i < n; i++) if (degree[i] > degree[best_node]) best_node = i;
        count++;
        edges.erase(remove_if(edges.begin(), edges.end(), [best_node](Edge e) {
            return e.u == best_node || e.v == best_node;
        }), edges.end());
    }
    return count;
}

int main() {
    // Configuración de la salida para mostrar 6 decimales
    cout << left << setw(10) << "Nodos" 
         << setw(25) << "T. Bruta (ms)" 
         << setw(25) << "T. Greedy (ms)" << endl;
    cout << string(60, '-') << endl;

    for (int n = 5; n <= 25; n += 5) {
        vector<Edge> edges;
        for (int i = 0; i < n; i++) edges.push_back({i, (i + 1) % n});

        // Medición Fuerza Bruta
        auto s1 = high_resolution_clock::now();
        brute_force_vc(n, edges);
        auto e1 = high_resolution_clock::now();
        duration<double, std::milli> t1 = e1 - s1;

        // Medición Greedy
        auto s2 = high_resolution_clock::now();
        greedy_vc(n, edges);
        auto e2 = high_resolution_clock::now();
        duration<double, std::milli> t2 = e2 - s2;

        cout << left << setw(10) << n 
            << fixed << setprecision(6) << setw(25) << t1.count() 
            << fixed << setprecision(6) << setw(25) << t2.count() << endl;
    }
    return 0;
}