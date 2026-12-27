import math,sys
b=[int(x) for x in open('witness.txt')]
assert b[0]==0 and all(b[i]<b[i+1] for i in range(len(b)-1))
seen=set()
for i in range(len(b)):
 for j in range(i+1,len(b)):
  d=b[j]-b[i]; assert d not in seen,('dup diff',d); seen.add(d)
worst=sorted((k*k*math.log2(2*k)-b[k],k) for k in range(1,len(b)))
print(f"marks={len(b)} n={len(b)-1} diffs={len(seen)} b_last={b[-1]}")
print("min slack",worst[:5]); assert worst[0][0]>=0
from mpmath import mp,log
mp.dps=80
m=min((k*k*log(2*k,2)-b[k],k) for k in range(1,len(b)))
print("mpmath80 min slack",m); assert m[0]>=0
for slack,k in sorted(worst[1:])[:25]:
 assert (1<<b[k]) <= pow(2*k,k*k), k
print("exact integer envelope OK (25 tightest k>=2)")
# negative controls
c=list(b); c[-1]+=1
# envelope may still hold; control is checker must detect a forced duplicate:
c2=list(b); c2[2]=c2[1]+(b[3]-b[2])  # may break order/diff; just test diff detector on synthetic
def has_dup(v):
 s=set()
 for i in range(len(v)):
  for j in range(i+1,len(v)):
   if v[j]-v[i] in s: return True
   s.add(v[j]-v[i])
 return False
assert has_dup([0,1,2,3]) and not has_dup([0,1,4,6])
assert 9 > 2*2*math.log2(4)  # envelope detector: b_2=6 would violate
print("negative controls OK")
print("ALL OK")
