#include "planner.h"
#include <iostream>
#include <random>
#include <iomanip>
#include <string>
using namespace std;
using namespace planner;
static void show(const Grid &g, const Result &r, bool labels = false)
{
    auto z = label_islands(g);
    cout << "Grid: " << g.size() << " x " << g[0].size() << "\nIslands: " << z.count << "\n";
    if (labels)
    {
        cout << "Island labels:\n";
        for (auto &row : z.id)
        {
            for (int x : row)
                cout << setw(3) << x;
            cout << '\n';
        }
    }
    cout << r.algorithm << ": ";
    if (!r.applicable)
        cout << "no bridge applicable (fewer than two islands)\n";
    else
        cout << "minimum bridge length = " << r.length << " water cell(s)\n";
    cout << "Bridge coordinates (row,column): ";
    for (auto [a, b] : r.path)
        cout << '(' << a << ',' << b << ") ";
    cout << "\nExplored cells: " << r.explored << ", queue pushes: " << r.pushes << ", neighbor checks: " << r.checks << ", candidate collisions: " << r.collisions << "\nRuntime: " << fixed << setprecision(3) << r.milliseconds << " ms; estimated auxiliary memory: " << r.memory_bytes << " bytes\n";
}
static Grid readgrid()
{
    int r, c;
    if (!(cin >> r >> c) || r <= 0 || c <= 0)
        throw runtime_error("expected positive row and column counts");
    Grid g(r, vector<int>(c));
    for (auto &row : g)
        for (int &x : row)
            if (!(cin >> x))
                throw runtime_error("not enough grid values");
    return g;
}
static bool validpath(const Grid &g, const Result &r)
{
    if (!r.applicable)
        return r.length == -1 || r.length == 0;
    if (r.path.empty())
        return false;
    int water = 0;
    for (size_t i = 0; i < r.path.size(); i++)
    {
        auto [a, b] = r.path[i];
        if (g[a][b] == 0)
            water++;
        if (i)
        {
            auto [x, y] = r.path[i - 1];
            if (abs(a - x) + abs(b - y) != 1)
                return false;
        }
    }
    return water == r.length && g[r.path.front().first][r.path.front().second] && g[r.path.back().first][r.path.back().second] && label_islands(g).id[r.path.front().first][r.path.front().second] != label_islands(g).id[r.path.back().first][r.path.back().second];
}
static void tests()
{
    int pass = 0, fail = 0;
    vector<Grid> cases = {{{0}}, {{1}}, {{1, 0, 1}}, {{1, 1}, {1, 1}}, {{1, 0, 0, 1}}, {{1, 0}, {0, 1}}, {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}, {{1, 0, 0, 0, 1}}};
    for (auto &g : cases)
    {
        auto a = repeated_bfs(g), b = multisource_bfs(g), c = oracle(g);
        bool ok = a.length == b.length && b.length == c.length && validpath(g, a) && validpath(g, b);
        cout << (ok ? "PASS" : "FAIL") << " fixed " << g.size() << "x" << g[0].size() << "\n";
        ok ? pass++ : fail++;
    }
    for (const Grid &bad : vector<Grid>{{}, {{1, 0}, {1}}, {{1, 2}}})
    {
        string error;
        bool ok = !validate(bad, error);
        cout << (ok ? "PASS" : "FAIL") << " invalid grid validation\n";
        ok ? pass++ : fail++;
    }
    mt19937 gen(123);
    for (int n = 0; n < 500; n++)
    {
        int r = 1 + gen() % 8, c = 1 + gen() % 8;
        Grid g(r, vector<int>(c));
        for (auto &row : g)
            for (auto &x : row)
                x = (gen() % 100 < 35);
        auto a = repeated_bfs(g), b = multisource_bfs(g), z = oracle(g);
        bool ok = a.length == b.length && b.length == z.length && validpath(g, a) && validpath(g, b);
        if (!ok)
            cout << "FAIL random seed=123 case=" << n << " " << r << "x" << c << " baseline=" << a.length << " multi=" << b.length << " oracle=" << z.length << "\n";
        ok ? pass++ : fail++;
    }
    cout << "Tests: " << pass << " PASS, " << fail << " FAIL\n";
    if (fail)
        exit(1);
}
int main(int argc, char **argv)
{
    string cmd = argc > 1 ? argv[1] : "help";
    try
    {
        if (cmd == "help" || cmd == "--help")
        {
            cout << "Island Bridge Planner\nCommands: baseline | multi | compare | test | random [rows cols seed density_percent]\nInput: rows cols followed by 0/1 grid values (baseline/multi/compare).\n";
            return 0;
        }
        if (cmd == "test")
        {
            tests();
            return 0;
        }
        if (cmd == "random")
        {
            int r = argc > 2 ? stoi(argv[2]) : 20, c = argc > 3 ? stoi(argv[3]) : 20, seed = argc > 4 ? stoi(argv[4]) : 123, d = argc > 5 ? stoi(argv[5]) : 25;
            mt19937 gen(seed);
            Grid g(r, vector<int>(c));
            for (auto &row : g)
                for (auto &x : row)
                    x = (int)(gen() % 100) < d;
            for (auto &row : g)
            {
                for (int x : row)
                    cout << x << ' ';
                cout << '\n';
            }
            auto b = multisource_bfs(g);
            show(g, b, true);
            return 0;
        }
        Grid g = readgrid();
        string e;
        if (!validate(g, e))
            throw runtime_error(e);
        if (cmd == "baseline")
            show(g, repeated_bfs(g), true);
        else if (cmd == "multi")
            show(g, multisource_bfs(g), true);
        else if (cmd == "compare")
        {
            auto a = repeated_bfs(g), b = multisource_bfs(g);
            show(g, a);
            show(g, b);
            cout << "Agreement: " << (a.length == b.length ? "yes" : "NO") << '\n';
        }
        else
            throw runtime_error("unknown command; run --help");
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << '\n';
        return 2;
    }
}
