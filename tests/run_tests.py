from pathlib import Path
import subprocess, sys
ROOT=Path(__file__).resolve().parents[1]
BIN=ROOT/'build'/'island_bridge'; passed=failed=0
def check(name,ok,detail=''):
    global passed,failed
    print(('PASS ' if ok else 'FAIL ')+name+(' — '+detail if detail else ''))
    if ok:passed+=1
    else:failed+=1
if not BIN.exists():raise SystemExit('Build first with: make')
core=subprocess.run([str(BIN),'test'],capture_output=True,text=True)
check('fixed and randomized oracle suite',core.returncode==0,core.stdout.splitlines()[-1] if core.stdout else core.stderr)
for name in ('narrow_channel','diagonal_only','one_island'):
    inp=(ROOT/'tests'/'test_cases'/f'{name}.txt').read_text()
    out=subprocess.run([str(BIN),'multi'],input=inp,capture_output=True,text=True)
    expected=(ROOT/'tests'/'expected_outputs'/f'{name}.txt').read_text().strip()
    check(name,out.returncode==0 and expected in out.stdout)
bad=(ROOT/'tests'/'test_cases'/'invalid_value.txt').read_text()
out=subprocess.run([str(BIN),'multi'],input=bad,capture_output=True,text=True)
check('reject invalid grid value',out.returncode==2 and '0 or 1' in out.stderr)
print(f'Test summary: {passed} PASS, {failed} FAIL')
raise SystemExit(1 if failed else 0)
