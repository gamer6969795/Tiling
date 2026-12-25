// Uncolored sweep, 1 bit per cell. sweep <strict|open> <h> <piece-size> <maxstates> "orients"
// Same argument as ../rectifiable-16/band.cpp. A sixth argument switches off the closed-pocket shortcut. FLAT prints the width of a finished rectangle (strict) or band.
#include <bits/stdc++.h>
using namespace std;static bool pock=true;typedef pair<int,int>P;typedef unsigned long long U;
template<int WD>struct B{U w[WD];bool operator==(const B&o)const{return !memcmp(w,o.w,sizeof w);}
 bool hit(const B&o)const{U r=0;for(int i=0;i<WD;i++)r|=w[i]&o.w[i];return r;}
 void add(const B&o){for(int i=0;i<WD;i++)w[i]|=o.w[i];}
 bool get(int i)const{return w[i>>6]>>(i&63)&1;}void set(int i){w[i>>6]|=1ULL<<(i&63);}
 int lead()const{for(int i=0;i<WD;i++)if(~w[i])return i*64+__builtin_ctzll(~w[i]);return WD*64;}
 bool zero()const{U r=0;for(int i=0;i<WD;i++)r|=w[i];return !r;}
 void shr(int s){int a=s>>6,b=s&63;for(int i=0;i<WD;i++){U v=i+a<WD?w[i+a]>>b:0;if(b&&i+a+1<WD)v|=w[i+a+1]<<(64-b);w[i]=v;}}
 U hash()const{U h=0x9e3779b97f4a7c15ULL;for(int i=0;i<WD;i++){h^=w[i];h*=0xff51afd7ed558ccdULL;h^=h>>32;}return h;}};
template<int WD>int run(bool open,int h,int n,size_t mx,vector<vector<P>>&O,int R){typedef B<WD> K;int S=R*h;
 struct Pl{K m;vector<int>nb;};vector<vector<Pl>>A(h);set<vector<P>>seen;
 for(auto&o:O){int H=0;for(auto&p:o)H=max(H,p.second+1);for(int Y=0;Y<(open?h:h-H+1);Y++){vector<P>q;for(auto&p:o)if(p.second+Y<h)q.push_back({p.first,p.second+Y});sort(q.begin(),q.end());int x0=q[0].first;for(auto&p:q)p.first-=x0;if(!seen.insert(q).second)continue;
  Pl a;memset(&a.m,0,sizeof a.m);set<int>nb;for(auto&p:q)a.m.set(p.first*h+p.second);for(auto&p:q){int x=p.first,y=p.second;if(x)nb.insert((x-1)*h+y);if(x+1<R)nb.insert((x+1)*h+y);if(y)nb.insert(x*h+y-1);if(y+1<h)nb.insert(x*h+y+1);}
  for(int i:nb)if(!a.m.get(i))a.nb.push_back(i);A[q[0].second].push_back(a);}}
 size_t cap=1;while(cap<mx*3/2)cap*=2;uint32_t*T=(uint32_t*)calloc(cap,4);K*Q=(K*)malloc(mx*sizeof(K));uint16_t*C=(uint16_t*)malloc(mx*2);size_t N=0;
 memset(&Q[0],0,sizeof(K));C[0]=0;N=1;T[Q[0].hash()&(cap-1)]=1;
 vector<int>st;st.reserve(S);vector<unsigned>vis(S,0);unsigned stamp=0;
 for(size_t q=0;q<N;q++){K s=Q[q];int row=0;while(s.get(row))row++;
  for(auto&a:A[row]){if(s.hit(a.m))continue;K t=s;t.add(a.m);bool dead=false;
   if(pock)for(int z:a.nb)if(!t.get(z)){stamp++;bool op=false;st.assign(1,z);vis[z]=stamp;for(size_t e=0;e<st.size();e++){int u=st[e],x=u/h,y=u%h;if(x==R-1||(open&&y==h-1)){op=true;break;}
      auto go=[&](int v){if(!t.get(v)&&vis[v]!=stamp){vis[v]=stamp;st.push_back(v);}};if(x)go(u-h);go(u+h);if(y)go(u-1);if(y+1<h)go(u+1);if((int)st.size()>4*n){op=true;break;}}
     if(!op&&st.size()%n){dead=true;break;}
     if(op)continue;}
   if(dead)continue;int f=t.lead()/h;t.shr(f*h);int col=C[q]+f;
   if(t.zero()){printf("FLAT width=%d states=%zu\n",col,N);return 0;}
   size_t i=t.hash()&(cap-1);bool dup=false;while(T[i]){if(Q[T[i]-1]==t){dup=true;break;}i=(i+1)&(cap-1);}if(dup)continue;
   Q[N]=t;C[N]=min(col,65000);T[i]=++N;if(N>=mx){printf("LIMIT column=%d\n",C[q]);return 0;}}}
 printf("IMPOSSIBLE states=%zu\n",N);return 0;}
int main(int c,char**v){pock=c<7;bool open=!strcmp(v[1],"open");int h=atoi(v[2]),n=atoi(v[3]);size_t mx=atoll(v[4]);vector<vector<P>>O;stringstream s(v[5]);string g;while(getline(s,g,'|')){stringstream t(g);string q;vector<P>o;while(t>>q){int a,b;sscanf(q.c_str(),"%d,%d",&a,&b);o.push_back({a,b});}O.push_back(o);}
 int R=0;for(auto&o:O)for(auto&p:o)R=max(R,p.first+1);R++;int S=R*h; // one spare column keeps pocket tests local
 if(S<=128)return run<2>(open,h,n,mx,O,R);if(S<=256)return run<4>(open,h,n,mx,O,R);if(S<=512)return run<8>(open,h,n,mx,O,R);puts("TOOBIG");}
