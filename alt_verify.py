# Second implementation: Sidon sums (i<=j) distinct <=> Golomb differences;
# envelope via Decimal natural logs at 60 digits.
from decimal import Decimal,getcontext
getcontext().prec=60
b=[int(x) for x in open('witness.txt')]
sums=set()
for i,x in enumerate(b):
 for y in b[i:]:
  assert x+y not in sums,('dup sum',x+y); sums.add(x+y)
ln2=Decimal(2).ln(); worst=None
for k in range(1,len(b)):
 env=Decimal(k*k)*(Decimal(2*k).ln()/ln2)
 slack=env-b[k]
 if worst is None or slack<worst[0]: worst=(slack,k)
 assert slack>=0,k
print(f"ALT OK marks={len(b)} sums={len(sums)} min_slack={worst}")
