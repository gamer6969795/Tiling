// All widths at once. L_r = set of bottom edges (one mask of already covered lower cells per column) left by
// fillings of the first r rows of a strip of ANY width between two walls, kept as a minimal DFA.
// flat edge in L_r  -> a W x r rectangle.  L_r empty -> no rectangle at all.  L_r = earlier L_s -> no rectangle at all.
// Colored version. A letter holds, 2 bits each: color of the finished cell above (0 if it no longer matters), then the colors of covered cells in the next rows.
// colw <colors> <maxrows> <maxstates> <maxseconds> "orients"
#include <bits/stdc++.h>
using namespace std;typedef unsigned u;typedef unsigned long long U;typedef pair<int,int>P;
struct D{vector<vector<pair<u,int>>>t;vector<char>acc;}; // start state 0
struct VH{template<class T>size_t operator()(const vector<T>&v)const{U h=v.size()*0x9e3779b97f4a7c15ULL;for(auto x:v){h^=(U)x+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2);h*=0xff51afd7ed558ccdULL;h^=h>>32;}return h;}};
static double lim;static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static void die(const char*s,int r,size_t n){printf("STOP %s row=%d size=%zu\n",s,r,n);exit(0);}
int main(int c,char**v){int C=atoi(v[1]);if(C>3){puts("at most 3 colors");return 1;}v++;int MR=atoi(v[1]);size_t MX=atoll(v[2]);lim=now()+atof(v[3]);vector<vector<u>>O;int R=0;
 {stringstream s(v[4]);string g;while(getline(s,g,'|')){stringstream t(g);string q;vector<u>m;while(t>>q){int a,b;sscanf(q.c_str(),"%d,%d",&a,&b);if((int)m.size()<=a)m.resize(a+1);m[a]|=1u<<(2*b);}O.push_back(m);R=max(R,(int)m.size());}}
 // L_0: every width >= 1 with a flat edge
 D A;A.t={{{0,1}},{{0,1}}};A.acc={0,1};map<vector<U>,int>seenL;vector<vector<U>>hist;
 for(int r=1;r<=MR;r++){
  // state: (state of L_{r-1}; previous column: old cells, new cells; claimed cells of the next R-1 columns). Fields: row r, r+1, ...
  unordered_map<vector<u>,int,VH>id;vector<vector<u>>st;vector<vector<pair<u,int>>>T;vector<char>ac;
  auto get=[&](vector<u>&k){auto it=id.emplace(k,(int)st.size());if(it.second)st.push_back(k);return it.first->second;};
  auto same=[](u x,u y){u d=x^y,z=~(d|d>>1)&0x55555555u;return z&(x|x>>1);}; // rows where both hold the same nonzero color
  auto occ=[](u x){return (x|x>>1)&0x55555555u;};
  vector<u>s0(R+2,0);get(s0);
  for(size_t i=0;i<st.size();i++){if(i%4096==0&&now()>lim)die("time",r,i);if(st.size()>MX*4)die("nfa",r,st.size());vector<u>k=st[i];T.emplace_back();bool z=true;for(int j=3;j<R+2;j++)z&=!k[j];ac.push_back(A.acc[k[0]]&&z);
   u po=k[1],pn=k[2];
   for(auto&e:A.t[k[0]]){u up=e.first&3,old=e.first>>2;vector<u>p(R+1,0);for(int j=0;j<R-1;j++)p[j]=k[3+j]; // p[j]: new cells in column j from here
    if(occ(old)&occ(p[0]))continue;
    if(same(old,pn))continue;                         // old here, new on the left
    auto okcol=[&](u n0){ // new cells of this column against old ones
      if(occ(old)&occ(n0))return false;if(same(n0,po))return false;if(same(n0,old<<2)||same(n0,old>>2))return false;if(up&&(n0&3)==up)return false;return true;};
    if(!okcol(p[0]))continue;
    function<void(size_t)>rec=[&](size_t o){u all=old|p[0];if(all&3){vector<u>n(R+2,0);n[0]=e.second;n[1]=old;n[2]=p[0];for(int j=1;j<R;j++)n[2+j]=p[j];
       // cells of the left column matter only where the next column could still get a different kind of neighbor: keep all
       int y=get(n);u out=all;if(all>>2&3)out&=~3u;T[i].push_back({out,y});}
      for(size_t q=o;q<O.size();q++){size_t w=O[q].size();bool ok=true;for(size_t j=0;j<w;j++)if(occ(p[j])&O[q][j]){ok=false;break;}if(!ok||(occ(old)&O[q][0]))continue;
       for(int c=1;c<=C;c++){auto col=[&](size_t j){return O[q][j]*(u)c;};
        // against new cells already placed: left, right, above, below
        bool g=!same(col(0),pn);for(size_t j=0;j<w&&g;j++){u x=col(j);g=!(same(x,p[j]<<2)||same(x,p[j]>>2)||(j>0&&same(x,p[j-1]))||(j+1<(size_t)R+1&&same(x,p[j+1])));}
        if(!g||!okcol(p[0]|col(0)))continue;
        for(size_t j=0;j<w;j++)p[j]|=col(j);rec(q+1);for(size_t j=0;j<w;j++)p[j]&=~(O[q][j]*3u);}}};
    rec(0);}}
  int N=st.size();{vector<vector<int>>rv(N);for(int i=0;i<N;i++)for(auto&e:T[i])rv[e.second].push_back(i);vector<char>co(N,0);vector<int>q;for(int i=0;i<N;i++)if(ac[i]){co[i]=1;q.push_back(i);}for(size_t a=0;a<q.size();a++)for(int b:rv[q[a]])if(!co[b]){co[b]=1;q.push_back(b);}
   if(!co[0]){printf("EMPTY row=%d\n",r);return 0;}
   for(int i=0;i<N;i++){vector<pair<u,int>>w;if(co[i])for(auto&e:T[i])if(co[e.second])w.push_back(e);sort(w.begin(),w.end());w.erase(unique(w.begin(),w.end()),w.end());T[i].swap(w);}}
  id.clear();st.clear();
  // subset construction
  D B;unordered_map<vector<int>,int,VH>S;vector<vector<int>>L;S[{0}]=0;L.push_back({0});
  for(size_t i=0;i<L.size();i++){if(i%1024==0&&now()>lim)die("time",r,i);if(L.size()>MX)die("dfa",r,L.size());vector<int>k=L[i];bool a=false;vector<pair<u,int>>al;for(int x:k){a|=ac[x];al.insert(al.end(),T[x].begin(),T[x].end());}sort(al.begin(),al.end());al.erase(unique(al.begin(),al.end()),al.end());B.acc.push_back(a);B.t.emplace_back();
   for(size_t x=0;x<al.size();){size_t y=x;vector<int>n;while(y<al.size()&&al[y].first==al[x].first)n.push_back(al[y++].second);auto it=S.emplace(n,(int)L.size());if(it.second)L.push_back(n);B.t[i].push_back({al[x].first,it.first->second});x=y;}}
  S.clear();L.clear();
  // minimize (partition refinement; every state is co-accessible)
  int n=B.t.size();vector<int>cl(n);int k=0;{ // Valmari-Lehtinen minimization, n log n
   vector<int>Ta,He;vector<u>La;for(int i=0;i<n;i++)for(auto&e:B.t[i]){Ta.push_back(i);La.push_back(e.first);He.push_back(e.second);}int mm=Ta.size();
   vector<int>W(max(n,mm)+2),Mk(max(n,mm)+2,0);int w=0;
   struct Pt{int z;vector<int>E,L,S,F,P;void init(int n){z=n>0;E.resize(n);L.resize(n);S.assign(n,0);F.assign(n+1,0);P.assign(n+1,0);for(int i=0;i<n;i++)E[i]=L[i]=i;if(z)P[0]=n;}
    void mark(int e,vector<int>&M,vector<int>&W,int&w){int s=S[e],i=L[e],j=F[s]+M[s];E[i]=E[j];L[E[i]]=i;E[j]=e;L[e]=j;if(!M[s]++)W[w++]=s;}
    void split(vector<int>&M,vector<int>&W,int&w){while(w){int s=W[--w],j=F[s]+M[s];if(j==P[s]){M[s]=0;continue;}if(M[s]<=P[s]-j){F[z]=F[s];P[z]=F[s]=j;}else{P[z]=P[s];F[z]=P[s]=j;}for(int i=F[z];i<P[z];i++)S[E[i]]=z;M[s]=M[z++]=0;}}}X,Y;
   X.init(n);for(int i=0;i<n;i++)if(B.acc[i])X.mark(i,Mk,W,w);X.split(Mk,W,w);
   Y.init(mm);if(mm){sort(Y.E.begin(),Y.E.end(),[&](int a,int b){return La[a]<La[b];});Y.z=0;u lab=La[Y.E[0]];Y.F[0]=0;for(int i=0;i<mm;i++){int t=Y.E[i];if(La[t]!=lab){lab=La[t];Y.P[Y.z++]=i;Y.F[Y.z]=i;}Y.S[t]=Y.z;Y.L[t]=i;}Y.P[Y.z++]=mm;}
   vector<int>hf(n+1,0),adj(mm);for(int x:He)hf[x+1]++;for(int i=0;i<n;i++)hf[i+1]+=hf[i];{vector<int>c=hf;for(int i=0;i<mm;i++)adj[c[He[i]]++]=i;}
   int b=1,cc=0;while(cc<Y.z){for(int i=Y.F[cc];i<Y.P[cc];i++)X.mark(Ta[Y.E[i]],Mk,W,w);X.split(Mk,W,w);cc++;while(b<X.z){for(int i=X.F[b];i<X.P[b];i++)for(int j=hf[X.E[i]];j<hf[X.E[i]+1];j++)Y.mark(adj[j],Mk,W,w);Y.split(Mk,W,w);b++;}}
   k=X.z;for(int i=0;i<n;i++)cl[i]=X.S[i];}
  D M;vector<int>rep(k,-1),ord;vector<int>num(k,-1);for(int i=0;i<n;i++)if(rep[cl[i]]<0)rep[cl[i]]=i;num[cl[0]]=0;ord.push_back(cl[0]);
  for(size_t i=0;i<ord.size();i++){int x=rep[ord[i]];M.acc.push_back(B.acc[x]);M.t.emplace_back();for(auto&e:B.t[x]){int y=cl[e.second];if(num[y]<0){num[y]=ord.size();ord.push_back(y);}M.t[i].push_back({e.first,num[y]});}}
  A=M;
  {vector<int>d(A.t.size(),-1),q{0};d[0]=0;for(size_t i=0;i<q.size();i++){int x=q[i];for(auto&e:A.t[x])if(e.first<4){if(A.acc[e.second]){printf("RECTANGLE %d x %d\n",d[x]+1,r);return 0;}if(d[e.second]<0){d[e.second]=d[x]+1;q.push_back(e.second);}}}}
  vector<U>sig;for(size_t i=0;i<A.t.size();i++){sig.push_back(A.acc[i]);for(auto&e:A.t[i])sig.push_back((U)e.first<<32|e.second);sig.push_back(~0ULL);}
  fprintf(stderr,"%d:%zu ",r,A.t.size());if(sig.size()<4000000){auto it=seenL.emplace(sig,r);if(!it.second){printf("REPEAT row=%d equals row=%d states=%zu\n",r,it.first->second,A.t.size());return 0;}}
 }
 printf("ROWS done %d states=%zu\n",MR,A.t.size());}
