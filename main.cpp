#include <voro++.hh>

#include <cmath>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
    using namespace voro;

    const std::string input_path = (argc > 1) ? argv[1] : std::string("data/input_2d.txt");

    constexpr int N = 25;
    const double L = 8.0;

    // Fully periodic orthorhombic 2D domain [0,L) x [0,L).
    container_poly_2d con(0.0, L, 0.0, L,
                          1, 1,
                          true, true,
                          8);

    // Load particles: "id x y r" per line.
    {
        std::ifstream in(input_path.c_str());
        if (!in) {
            std::cerr << "Failed to open input file: " << input_path << "\n";
            return 2;
        }

        int id;
        double x, y, r;
        int count = 0;
        while (in >> id >> x >> y >> r) {
            con.put(id, x, y, r);
            ++count;
        }
        if (count != N) {
            std::cerr << "Expected " << N << " particles, but read " << count
                      << " from " << input_path << "\n";
            return 3;
        }
    }

    // Compute total area and collect neighbor sets (IDs in [0, N-1]).
    double area_sum = 0.0;
    std::vector<std::set<int>> neigh(N);

    // Debug snapshots for two particles (same IDs as the 3D repro).
    struct CellInfo {
        bool seen = false;
        double area = 0.0;
        int vertex_count = 0;
        std::set<int> neighbors_all;
    };
    CellInfo info0, info9;

    {
        voronoicell_neighbor_2d cell;
        for (container_poly_2d::iterator it = con.begin(); it < con.end(); it++) {
            int pid = con.pid(it);
            double x, y;
            con.pos(it, x, y);

            if (!con.compute_cell(cell, it)) {
                std::cerr << "compute_cell failed for pid=" << pid << "\n";
                return 4;
            }

            const double a = cell.area();
            area_sum += a;

            std::vector<int> n;
            cell.neighbors(n);

            std::set<int> uniq(n.begin(), n.end());

            for (int nb : uniq) {
                if (nb >= 0 && nb < N && nb != pid) {
                    neigh[pid].insert(nb);
                }
            }

            if (pid == 0) {
                info0.seen = true;
                info0.area = a;
                info0.vertex_count = cell.p;
                info0.neighbors_all = uniq;
            } else if (pid == 9) {
                info9.seen = true;
                info9.area = a;
                info9.vertex_count = cell.p;
                info9.neighbors_all = uniq;
            }
        }
    }

    std::cout << "Total area sum: " << area_sum << " (expected " << (L * L) << ")\n";

    if (!info0.seen || !info9.seen) {
        std::cerr << "Did not see pid 0 and/or pid 9 during iteration\n";
        return 5;
    }

    auto print_info = [](int pid, const CellInfo& ci) {
        std::cout << "\nPID " << pid << "\n";
        std::cout << "  area: " << ci.area << "\n";
        std::cout << "  vertex_count: " << ci.vertex_count << "\n";
        std::cout << "  unique neighbor IDs: ";
        for (int n : ci.neighbors_all) std::cout << n << " ";
        std::cout << "\n";
    };

    print_info(0, info0);
    print_info(9, info9);

    // Reciprocity check: for all i->j edges where i,j are in [0,N-1],
    // require j also lists i. (Negative neighbor IDs can be valid due to
    // periodic self-images; we ignore them here.)
    int violations = 0;
    std::vector<std::pair<int,int>> first;
    for (int i = 0; i < N; ++i) {
        for (int j : neigh[i]) {
            if (neigh[j].find(i) == neigh[j].end()) {
                ++violations;
                if (first.size() < 5) first.emplace_back(i, j);
            }
        }
    }

    std::cout << "\nReciprocity violations: " << violations << "\n";
    if (!first.empty()) {
        std::cout << "First mismatches:";
        for (auto &p : first) std::cout << " (" << p.first << "->" << p.second << ")";
        std::cout << "\n";
    }

    // Keep the classic pair check too (mirrors the 3D repro output).
    const bool zero_has_9 = (neigh[0].find(9) != neigh[0].end());
    const bool nine_has_0 = (neigh[9].find(0) != neigh[9].end());
    std::cout << "Pair check: pid 0 has 9: " << (zero_has_9 ? "YES" : "NO")
              << ", pid 9 has 0: " << (nine_has_0 ? "YES" : "NO") << "\n";

    return 0;
}
