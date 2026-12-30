from pathlib import Path
import subprocess,sys
assert subprocess.check_output([sys.executable,'measure.py','--verify'])==Path('results.txt').read_bytes()
for f,check in [('clean.log','125 tests passed'),('red.log','2 out of 128 tests failed'),('green.log','128 tests passed')]:
 assert check in Path(f).read_text()
for version in ('base','fixed'):
 expected=[]
 for end in (5,0,8):
  stop=end or 8
  boundary=5 if version=='fixed' else stop+1
  expected.extend([f'request 2..{end} sender=9',f'35=4 34=2 43=Y 123=Y 36={boundary}'])
  if version=='fixed':
   expected.extend(f'35=D 34={i} 43=Y 11=LAB{i}' for i in range(5,stop+1))
 assert expected==[x.strip() for x in Path(version+'.trace').read_text().splitlines()]
print('Recorded test counts, protocol traces and benchmark summaries match.')
