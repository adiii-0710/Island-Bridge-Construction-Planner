#include "planner.h"
#include <queue>
#include <chrono>
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace planner
{
    static const int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    bool validate(const Grid &g, std::string &e)
    {
        if (g.empty())
        {
            e = "grid must contain at least one row";
            return false;
        }
        if (g[0].empty())
        {
            e = "grid rows must not be empty";
            return false;
        }
        for (auto &r : g)
        {
            if (r.size() != g[0].size())
            {
                e = "grid must be rectangular";
                return false;
            }
            for (int x : r)
                if (x != 0 && x != 1)
                {
                    e = "grid values must be 0 or 1";
                    return false;
                }
        }
        return true;
    }
    Labeled label_islands(const Grid &g)
    {
        int R = g.size(), C = g[0].size();
        Labeled z;
        z.id.assign(R, std::vector<int>(C));
        std::queue<Cell> q;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                if (g[r][c] && !z.id[r][c])
                {
                    ++z.count;
                    z.id[r][c] = z.count;
                    q.push({r, c});
                    while (!q.empty())
                    {
                        auto [a, b] = q.front();
                        q.pop();
                        for (int d = 0; d < 4; d++)
                        {
                            int x = a + dr[d], y = b + dc[d];
                            if (x >= 0 && x < R && y >= 0 && y < C && g[x][y] && !z.id[x][y])
                                z.id[x][y] = z.count, q.push({x, y});
                        }
                    }
                }
        return z;
    }
    static std::vector<Cell> trace(const std::vector<int> &p, int x, int C)
    {
        std::vector<Cell> v;
        while (x >= 0)
        {
            v.push_back({x / C, x % C});
            x = p[x];
        }
        return v;
    }
    Result multisource_bfs(const Grid &g)
    {
        auto t = std::chrono::steady_clock::now();
        int R = g.size(), C = g[0].size(), N = R * C;
        auto lab = label_islands(g);
        Result o;
        o.algorithm = "Multi-source BFS";
        o.islands = lab.count;
        o.applicable = lab.count >= 2;
        if (!o.applicable)
        {
            o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
            return o;
        }
        std::vector<int> owner(N), dist(N, -1), par(N, -1);
        std::queue<int> q;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                if (g[r][c])
                {
                    int x = r * C + c;
                    owner[x] = lab.id[r][c];
                    dist[x] = 0;
                    q.push(x);
                    o.pushes++;
                }
        int best = std::numeric_limits<int>::max(), bu = -1, bv = -1;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            o.explored++;
            int r = u / C, c = u % C;
            for (int d = 0; d < 4; d++)
            {
                o.checks++;
                int a = r + dr[d], b = c + dc[d];
                if (a < 0 || a >= R || b < 0 || b >= C)
                    continue;
                int v = a * C + b;
                if (owner[v] == 0)
                {
                    owner[v] = owner[u];
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                    q.push(v);
                    o.pushes++;
                }
                else if (owner[v] != owner[u])
                {
                    o.collisions++;
                    int cand = dist[u] + dist[v];
                    if (cand < best || (cand == best && std::pair<int, int>(u, v) < std::pair<int, int>(bu, bv)))
                    {
                        best = cand;
                        bu = u;
                        bv = v;
                    }
                }
            }
        }
        if (best != std::numeric_limits<int>::max())
        {
            o.length = best;
            auto a = trace(par, bu, C), b = trace(par, bv, C);
            std::reverse(a.begin(), a.end());
            o.path = a;
            o.path.insert(o.path.end(), b.begin(), b.end());
        }
        o.memory_bytes = (long long)N * (sizeof(int) * 5 + sizeof(Cell));
        o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
        return o;
    }
    Result repeated_bfs(const Grid &g)
    {
        auto t = std::chrono::steady_clock::now();
        int R = g.size(), C = g[0].size(), N = R * C;
        auto lab = label_islands(g);
        Result o;
        o.algorithm = "Repeated BFS";
        o.islands = lab.count;
        o.applicable = lab.count >= 2;
        if (!o.applicable)
        {
            o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
            return o;
        }
        int best = std::numeric_limits<int>::max();
        for (int source = 1; source <= lab.count; source++)
        {
            std::vector<int> d(N, -1), p(N, -1);
            std::queue<int> q;
            for (int r = 0; r < R; r++)
                for (int c = 0; c < C; c++)
                    if (lab.id[r][c] == source)
                    {
                        int x = r * C + c;
                        d[x] = 0;
                        q.push(x);
                        o.pushes++;
                    }
            while (!q.empty())
            {
                int u = q.front();
                q.pop();
                o.explored++;
                int r = u / C, c = u % C;
                for (int k = 0; k < 4; k++)
                {
                    o.checks++;
                    int a = r + dr[k], b = c + dc[k];
                    if (a < 0 || a >= R || b < 0 || b >= C)
                        continue;
                    int v = a * C + b;
                    if (lab.id[v / C][v % C] && lab.id[v / C][v % C] != source)
                    {
                        o.collisions++;
                        int cand = d[u];
                        if (cand < best)
                        {
                            best = cand;
                            auto path = trace(p, u, C);
                            std::reverse(path.begin(), path.end());
                            path.push_back({v / C, v % C});
                            o.path = path;
                        }
                        continue;
                    }
                    if (d[v] < 0)
                    {
                        d[v] = d[u] + (g[a][b] ? 0 : 1);
                        p[v] = u;
                        q.push(v);
                        o.pushes++;
                    }
                }
            }
        }
        o.length = best == std::numeric_limits<int>::max() ? -1 : best;
        o.memory_bytes = (long long)N * (sizeof(int) * 4 + sizeof(Cell));
        o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
        return o;
    }
    Result oracle(const Grid &g)
    { // Pairwise independent BFS, unit cost for entering water; small-grid oracle.
        auto t = std::chrono::steady_clock::now();
        auto lab = label_islands(g);
        Result o;
        o.algorithm = "Pairwise oracle";
        o.islands = lab.count;
        o.applicable = lab.count >= 2;
        if (!o.applicable)
        {
            o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
            return o;
        }
        int R = g.size(), C = g[0].size(), N = R * C, best = std::numeric_limits<int>::max();
        for (int s = 1; s <= lab.count; s++)
        {
            std::vector<int> d(N, -1);
            std::queue<int> q;
            for (int r = 0; r < R; r++)
                for (int c = 0; c < C; c++)
                    if (lab.id[r][c] == s)
                    {
                        int x = r * C + c;
                        d[x] = 0;
                        q.push(x);
                    }
            while (!q.empty())
            {
                int u = q.front();
                q.pop();
                for (int k = 0; k < 4; k++)
                {
                    int a = u / C + dr[k], b = u % C + dc[k];
                    if (a < 0 || a >= R || b < 0 || b >= C)
                        continue;
                    int v = a * C + b;
                    if (lab.id[a][b] && lab.id[a][b] != s)
                    {
                        best = std::min(best, d[u]);
                        continue;
                    }
                    int nd = d[u] + (g[a][b] ? 0 : 1);
                    if (d[v] < 0 || nd < d[v])
                    {
                        d[v] = nd;
                        q.push(v);
                    }
                }
            }
        }
        o.length = best == std::numeric_limits<int>::max() ? -1 : best;
        o.milliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
        return o;
    }
}
