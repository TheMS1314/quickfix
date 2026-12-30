import subprocess,csv,statistics,sys
if '--verify' not in sys.argv:
 with open('timings.csv','w') as f:
  w=csv.writer(f);w.writerow(['block','version','case','width','microseconds'])
  for block in range(12):
   for v in (['base','fixed'] if block%2==0 else ['fixed','base']):
    for line in subprocess.check_output(['bash','run.sh',v,'bench'],text=True).splitlines():
     k,a,b=line.split(',')
     if k=='oracle':
      assert (int(a),int(b))==((3121 if v=='base' else 0),0)
     w.writerow([block,v,k,a,b])
rows=list(csv.reader(open('timings.csv')))[1:]
assert len(rows)==144
for v in ['base','fixed']:
 for i in range(12):
  block=[r[2:] for r in rows if r[:2]==[str(i),v]]
  assert block[0]==['oracle','3121' if v=='base' else '0','0']
  assert [int(r[1]) for r in block[1:]]==[1000,100000,1000000,10000000,1001000]
for width in (1000,100000,1000000,10000000,1001000):
 a,b=[[float(r[4]) for r in rows if r[1]==v and r[2]=='time' and int(r[3])==width] for v in ('base','fixed')]
 x,y=map(statistics.median,(a,b))
 print(f'{width:>8}  {x:.2f} us -> {y:.2f} us  {x/y:.2f}x  faster in {sum(j<i for i,j in zip(a,b))}/12')
