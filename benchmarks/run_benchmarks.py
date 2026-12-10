import csv, os, platform, statistics, subprocess, sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
os.environ.setdefault('MPLCONFIGDIR', str(ROOT/'.mplconfig'))
import pandas as pd
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
out=ROOT/'benchmarks'/'raw_results.csv'
with out.open('w',newline='') as f:
    subprocess.run([str(ROOT/'build'/'benchmark')],stdout=f,check=True)
df=pd.read_csv(out)
summary=df.groupby(['size','density','scenario','algorithm'],as_index=False).agg(bridge_length=('bridge_length','median'),explored_cells=('explored_cells','median'),runtime_ms_median=('runtime_ms','median'),runtime_ms_mean=('runtime_ms','mean'),estimated_aux_bytes=('estimated_aux_bytes','median'),correct=('correct','min'))
summary.to_csv(ROOT/'benchmarks'/'summary_results.csv',index=False)
for field,title,ylabel,name in [('runtime_ms_median','Runtime by grid size','Median runtime (ms)','runtime_comparison.png'),('explored_cells','Explored cells by grid size','Median explored cells','explored_cells.png'),('estimated_aux_bytes','Estimated auxiliary memory','Estimated bytes','memory_comparison.png')]:
    fig,ax=plt.subplots(figsize=(8,5))
    for (alg,density),g in summary[summary.scenario=='random'].groupby(['algorithm','density']):
        ax.plot(g['size'],g[field],marker='o',label=f'{alg}, density {density}%')
    ax.set(title=title,xlabel='Grid dimensions (N x N)',ylabel=ylabel);ax.grid(True,alpha=.25);ax.legend(fontsize=8);fig.tight_layout();fig.savefig(ROOT/'graphs'/name,dpi=150);plt.close(fig)
compiler=subprocess.run(['clang++','--version'],capture_output=True,text=True).stdout.splitlines()[0]
(ROOT/'benchmarks'/'environment.txt').write_text(f"OS: {platform.platform()}\nCPU: {platform.machine()} (model string unavailable in this environment)\nRAM: unavailable; system memory query is restricted\nCompiler: {compiler}\nPython: {sys.version.split()[0]}\nPandas: {pd.__version__}\nMatplotlib: {matplotlib.__version__}\nRepetitions: 5 per size/density/algorithm; seeds fixed by generator\nCompile flags: C++17 -O2 -Wall -Wextra -pedantic\nMemory values: implementation-based auxiliary-storage estimates, not OS peak RSS\n")
if not (df.correct==1).all(): raise SystemExit('correctness mismatch in benchmark rows')
print(f'Wrote {len(df)} raw rows and {len(summary)} summaries; all correctness flags pass.')
