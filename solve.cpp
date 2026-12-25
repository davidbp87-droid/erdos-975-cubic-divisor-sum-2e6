// Exact T(X)=sum_{n<=X} tau(n^3+2) by root sieve.
// For each prime p<=P (=X), roots of x^3=-2 mod p are found exactly
// (closed form p=2 mod 3; Legendre splitting via gcd(x^3+2,(x+a)^((p-1)/2)-1)
// for p=1 mod 3), then p is divided out of rem[n] for n in root progressions.
// Remaining cofactor has prime factors > X; since n^3+2 <= X^3+2 < (X+3)^3,
// it has at most two prime factors: 1, prime, prime square, or product of
// two distinct primes (distinguished by Miller-Rabin + integer sqrt).
#include <bits/stdc++.h>
using namespace std;
using u64=uint64_t; using i64=int64_t; using u128=__uint128_t;
static i64 modpow(i64 a,i64 e,i64 m){i64 r=1%m;a%=m;if(a<0)a+=m;while(e){if(e&1)r=r*a%m;a=a*a%m;e>>=1;}return r;}
// poly coeff low->high mod p, trimmed
using Poly=vector<i64>;
static Poly trim(Poly a,i64 p){for(auto&c:a){c%=p;if(c<0)c+=p;}while(a.size()>1&&a.back()==0)a.pop_back();return a;}
static int deg(const Poly&a){return (int)a.size()-1;}
static Poly polymod(Poly a,const Poly&b,i64 p){a=trim(a,p);int db=deg(b);i64 inv=modpow(b.back(),p-2,p);
 while(deg(a)>=db&&!(a.size()==1&&a[0]==0)){int d=deg(a)-db;i64 c=a.back()*inv%p; if((int)a.size()<d+db+1)a.resize(d+db+1,0);
  for(int i=0;i<=db;i++){a[d+i]=(a[d+i]-c*b[i])%p;} a=trim(a,p);} return a;}
static Poly polygcd(Poly a,Poly b,i64 p){while(!(b.size()==1&&b[0]==0)){Poly r=polymod(a,b,p);a=b;b=r;}return a;}
// multiply polys degree<3 modulo x^3+2
static array<i64,3> mulmodf(array<i64,3> A,array<i64,3> B,i64 p){
 i64 c[5]={0,0,0,0,0}; for(int i=0;i<3;i++)for(int j=0;j<3;j++)c[i+j]=(c[i+j]+A[i]*B[j])%p;
 // x^3=-2, x^4=-2x
 c[1]=(c[1]-2*c[4])%p; c[0]=(c[0]-2*c[3])%p;
 array<i64,3> r; for(int i=0;i<3;i++){r[i]=c[i]%p;if(r[i]<0)r[i]+=p;} return r;}
static vector<i64> roots_mod_p(i64 p){
 if(p==2)return {0}; if(p==3)return {1};
 if(p%3==2){ i64 r=modpow(p-2,(2*p-1)/3,p); return {r}; }
 // p=1 mod 3
 if(modpow(p-2,(p-1)/3,p)!=1) return {};
 // find one root by splitting
 mt19937_64 rng(88172645463325252ULL ^ (u64)p);
 Poly f={2,0,0,1};
 i64 root=-1;
 for(int trial=0;trial<200 && root<0;trial++){
   i64 a = trial==0?0:(i64)(rng()%p);
   array<i64,3> base={a,1,0}, res={1,0,0}; i64 e=(p-1)/2;
   while(e){ if(e&1)res=mulmodf(res,base,p); base=mulmodf(base,base,p); e>>=1; }
   res[0]=(res[0]-1+p)%p;
   Poly h={res[0],res[1],res[2]}; h=trim(h,p);
   if(h.size()==1&&h[0]==0) continue;
   Poly g=polygcd(f,h,p);
   if(deg(g)==1){ root=(p-g[0]*modpow(g[1],p-2,p)%p)%p; }
   else if(deg(g)==2){ Poly q=polymod(f,g,p); (void)q; // quotient degree1: synthetic
     // f=(x-r)(x^2+ux+v); g proportional to quadratic factor or linear*? deg2 gcd => quotient linear
     // divide f by g manually:
     Poly rem=f; Poly quot(2,0); i64 inv=modpow(g.back(),p-2,p);
     for(int d=1;d>=0;d--){ i64 c=rem[d+2]*inv%p; quot[d]=c; for(int i=0;i<3;i++){rem[d+i]=(rem[d+i]-c*g[i])%p;} }
     root=(p-quot[0]*modpow(quot[1],p-2,p)%p)%p;
   }
 }
 if(root<0){fprintf(stderr,"root find failed p=%lld\n",(long long)p);exit(1);}
 // primitive cube root of unity
 i64 om=1; for(i64 g=2;;g++){om=modpow(g,(p-1)/3,p); if(om!=1)break;}
 vector<i64> r={root, root*om%p, root*om%p*om%p};
 sort(r.begin(),r.end()); return r;
}
static u64 mulmod64(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powmod64(u64 a,u64 d,u64 m){u64 r=1;while(d){if(d&1)r=mulmod64(r,a,m);a=mulmod64(a,a,m);d>>=1;}return r;}
static bool isPrime64(u64 n){ if(n<2)return false; for(u64 p:{2,3,5,7,11,13,17,19,23,29,31,37}){if(n%p==0)return n==p;}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(u64 a:{2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL}){if(a%n==0)continue;u64 x=powmod64(a,d,n);if(x==1||x==n-1)continue;bool comp=true;for(int r=1;r<s;r++){x=mulmod64(x,x,n);if(x==n-1){comp=false;break;}}if(comp)return false;} return true;}
static u64 isqrt64(u64 n){ u64 r=sqrt((long double)n); while((u128)(r+1)*(r+1)<=n)r++; while((u128)r*r>n)r--; return r;}
int main(int argc,char**argv){
 i64 X=atoll(argv[1]);
 vector<u64> rem(X+1); vector<uint32_t> tau(X+1,1);
 for(i64 n=1;n<=X;n++) rem[n]=(u64)n*n*n+2;
 // primes to X
 vector<bool> comp(X+1); vector<i64> primes;
 for(i64 i=2;i<=X;i++) if(!comp[i]){primes.push_back(i); if(i*i<=X) for(i64 j=i*i;j<=X;j+=i)comp[j]=true;}
 long long markings=0;
 for(i64 p:primes){
   auto roots=roots_mod_p(p);
   for(i64 r:roots){
     i64 start = r==0? p : r; // n>=1, n=r mod p; if r=0 start=p (n=0 excluded)
     if(r!=0 && start==0) start=p;
     for(i64 n=start;n<=X;n+=p){
       markings++;
       if(rem[n]%(u64)p!=0){fprintf(stderr,"root mismatch n=%lld p=%lld\n",(long long)n,(long long)p);return 1;}
       int e=0; while(rem[n]%(u64)p==0){rem[n]/=(u64)p;e++;}
       tau[n]*=(e+1);
     }
   }
 }
 long long T=0; long long Q=0; uint32_t maxtau=0; i64 argmax=0;
 vector<i64> checkpoints={100,300,1000,3000,10000,30000,100000,200000,500000,1000000,2000000};
 size_t ci=0;
 for(i64 n=1;n<=X;n++){
   u64 c=rem[n];
   if(c>1){
     if(isPrime64(c)) tau[n]*=2;
     else { u64 s=isqrt64(c); if(s*s==c){ if(!isPrime64(s)){fprintf(stderr,"cofactor square nonprime n=%lld\n",(long long)n);return 1;} tau[n]*=3; }
            else tau[n]*=4; } // product of two distinct primes
   }
   T+=tau[n]; if(tau[n]%2==1)Q++;
   if(tau[n]>maxtau){maxtau=tau[n];argmax=n;}
   while(ci<checkpoints.size()&&checkpoints[ci]==n){printf("checkpoint X=%lld T=%lld\n",(long long)n,T);ci++;}
 }
 printf("X=%lld T=%lld Q=%lld maxtau=%u argmax=%lld markings=%lld primes=%zu\n",(long long)X,T,Q,maxtau,(long long)argmax,markings,primes.size());
 return 0;
}
