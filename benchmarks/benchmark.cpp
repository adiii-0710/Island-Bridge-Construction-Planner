#include "planner.h"
#include <iostream>
#include <random>
#include <chrono>
using namespace planner;
static void run(const Grid&g,int density,const std::string&scenario){auto a=repeated_bfs(g),b=multisource_bfs(g);bool ok=a.length==b.length;for(auto z:{a,b})std::cout<<std::max(g.size(),g[0].size())<<','<<g.size()<<','<<g[0].size()<<','<<z.islands<<','<<density<<','<<scenario<<','<<z.algorithm<<','<<z.length<<','<<z.explored<<','<<z.pushes<<','<<z.checks<<','<<z.collisions<<','<<z.milliseconds<<','<<z.memory_bytes<<','<<(ok?1:0)<<'\n';}
int main(){std::cout<<"size,rows,cols,islands,density,scenario,algorithm,bridge_length,explored_cells,queue_pushes,neighbor_checks,collisions,runtime_ms,estimated_aux_bytes,correct\n";for(int n:{32,64,128,256})for(int den:{10,35})for(int rep=0;rep<5;rep++){unsigned seed=1234+n*7+den*31+rep;std::mt19937 rng(seed);Grid g(n,std::vector<int>(n));for(auto&r:g)for(auto&x:r)x=static_cast<int>(rng()%100)<den;g[0][0]=g[n-1][n-1]=1;run(g,den,"random");}
 for(int rep=0;rep<5;rep++){Grid few(256,std::vector<int>(256));for(int r=0;r<20;r++)for(int c=0;c<20;c++){few[r][c]=1;few[255-r][255-c]=1;}run(few,1,"few_islands");Grid open(256,std::vector<int>(256));open[0][0]=open[255][255]=1;run(open,0,"large_open_water");Grid channel(1,std::vector<int>(256));channel[0][0]=channel[0][255]=1;run(channel,1,"narrow_channel");Grid many(32,std::vector<int>(32));for(int r=0;r<32;r++)for(int c=0;c<32;c++)many[r][c]=((r+c)%2==0);run(many,50,"many_islands");} }
