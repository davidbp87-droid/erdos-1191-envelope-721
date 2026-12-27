#include <bits/stdc++.h>
using namespace std;
const int MAXV=8500000; const int W=(MAXV+63)/64; const int OFF=MAXV;
double envv(int k){return (double)k*k*log2(2.0*k);}
struct State{
 vector<int> b; vector<uint64_t> S,F;
 State():S(2*W,0),F(W,0){S[OFF>>6]|=1ULL<<(OFF&63); F[0]=1; b={0};}
 void add(int x){
  for(int y:b){int d=x-y; S[(OFF+d)>>6]|=1ULL<<((OFF+d)&63); S[(OFF-d)>>6]|=1ULL<<((OFF-d)&63);}
  long long src0=(long long)OFF-x; long long ws=src0>>6; int bs=(int)(src0&63);
  for(int i=0;i<W;i++){long long j=i+ws; uint64_t v=0;
   if(j>=0&&j<(long long)S.size()) v=S[j]>>bs;
   if(bs&&j+1>=0&&j+1<(long long)S.size()) v|=S[j+1]<<(64-bs);
   F[i]|=v;}
  b.push_back(x);
 }
 vector<int> choices(int R) const{
  vector<int> out; int x=b.back()+1;
  while((int)out.size()<R && x<MAXV){ if(!((F[x>>6]>>(x&63))&1ULL)) out.push_back(x); x++; }
  return out;
 }
 double density(int lo,int hi) const{
  if(hi>=MAXV)hi=MAXV-1; long long cnt=0;
  for(int i=lo>>6;i<=(hi>>6);i++){uint64_t w=F[i];
   if(i==(lo>>6)) w&=~0ULL<<(lo&63);
   if(i==(hi>>6) && (hi&63)!=63) w&=(1ULL<<((hi&63)+1))-1;
   cnt+=__builtin_popcountll(w);}
  return (double)cnt/(hi-lo+1);
 }
};
int main(int argc,char**argv){
 int START=argc>1?atoi(argv[1]):450;
 int WIDTH=argc>2?atoi(argv[2]):24;
 int R=argc>3?atoi(argv[3]):8;
 double ALPHA=argc>4?atof(argv[4]):0.5;
 int KMAX=argc>5?atoi(argv[5]):850;
 unsigned seed=argc>6?atoi(argv[6]):1;
 mt19937 rng(seed);
 State base;
 for(int k=1;k<=START;k++){int x=base.choices(1)[0]; base.add(x);}
 printf("base k=%d b=%d ratio=%.4f\n",START,base.b.back(),base.b.back()/envv(START)); fflush(stdout);
 vector<State> beam; beam.push_back(std::move(base));
 for(int k=START+1;k<=KMAX;k++){
  struct Cand{double score; State st;};
  vector<Cand> cands;
  for(auto &st: beam){
   for(int x: st.choices(R)){
    if(x>envv(k)) continue;
    State ns=st; ns.add(x);
    double score = x/envv(k) + ALPHA*ns.density(x+1,(int)envv(min(k+30,KMAX))) + 1e-4*(rng()%1000)/1000.0;
    cands.push_back({score,std::move(ns)});
   }
  }
  if(cands.empty()){printf("DEAD at k=%d\n",k); break;}
  sort(cands.begin(),cands.end(),[](auto&a,auto&b){return a.score<b.score;});
  beam.clear(); set<int> seenb;
  for(auto &c: cands){ if((int)beam.size()>=WIDTH) break;
   if(seenb.count(c.st.b.back()) && (int)beam.size()>=WIDTH/2) continue;
   seenb.insert(c.st.b.back()); beam.push_back(std::move(c.st)); }
  int bestb=INT_MAX; for(auto&st:beam) bestb=min(bestb,st.b.back());
  printf("k=%d beam=%zu bestb=%d ratio=%.4f env=%.0f\n",k,beam.size(),bestb,bestb/envv(k),envv(k)); fflush(stdout);
  // checkpoint best-ratio state
  State* best=&beam[0]; for(auto&st:beam) if(st.b.back()<best->b.back()) best=&st;
  FILE*f=fopen("beam_witness.txt","w"); for(int x:best->b) fprintf(f,"%d\n",x); fclose(f);
  FILE*g=fopen("beam_checkpoint.txt","w"); fprintf(g,"k=%d b=%d width=%d R=%d alpha=%g seed=%u\n",k,best->b.back(),WIDTH,R,ALPHA,seed); fclose(g);
 }
 return 0;
}
