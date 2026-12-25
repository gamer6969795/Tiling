// All widths at once. L_r = set of bottom edges (one mask of already covered lower cells per column) left by
// fillings of the first r rows of a strip of ANY width between two walls, kept as a minimal DFA.
// flat edge in L_r  -> a W x r rectangle.  L_r empty -> no rectangle at all.  L_r = earlier L_s -> no rectangle at all.
// allw <maxrows> <maxstates> <maxseconds> "orients"
#include <bits/stdc++.h>
using namespace std;typedef unsigned u;typedef unsigned long long U;typedef pair<int,int>P;
struct D{vector<vector<pair<u,int>>>t;vector<char>acc;}; // start state 0
struct VH{template<class T>size_t operator()(const vector<T>&v)const{U h=v.size()*0x9e3779b97f4a7c15ULL;for(auto x:v){h^=(U)x+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2);h*=0xff51afd7ed558ccdULL;h^=h>>32;}return h;}};
static double lim;static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static void die(const char*s,int r,size_t n){printf("STOP %s row=%d size=%zu\n",s,r,n);exit(0);}
int main(int c,char**v){int MR=atoi(v[1]);size_t MX=atoll(v[2]);lim=now()+atof(v[3]);vector<vector<u>>O;int R=0;
 {stringstream s(v[4]);string g;while(getline(s,g,'|')){stringstream t(g);string q;vector<u>m;while(t>>q){int a,b;sscanf(q.c_str(),"%d,%d",&a,&b);if((int)m.size()<=a)m.resize(a+1);m[a]|=1u<<b;}O.push_back(m);R=max(R,(int)m.size());}}
 // K = edges of the form ( EL+ 0^n ER+ )+ , n>=0, from wall to wall
 // START=flat|K   AT=row whose edges must lie in K (0: no filter)
 bool fromK=!strcmp(getenv("START"),"K");const int LOOK=atoi(getenv("AT"));
 vector<vector<u>> EL={{3,3,3,3,3,3,1,0},{0,0,0,0,0,0,1,3}},ER;for(auto e:EL){reverse(e.begin(),e.end());ER.push_back(e);}
 vector<vector<pair<u,int>>>N(1);auto nw=[&](){N.emplace_back();return (int)N.size()-1;};
 auto path=[&](int x,vector<u>&e,int y){for(size_t i=0;i<e.size();i++){int z=i+1==e.size()?y:nw();N[x].push_back({e[i],z});x=z;}};
 int inL=nw(),flat=nw(),inR=nw();
 for(auto&e:EL){path(0,e,inL);path(inL,e,inL);path(inR,e,inL);} N[inL].push_back({0,flat});N[flat].push_back({0,flat});
 for(auto&e:ER){path(inL,e,inR);path(flat,e,inR);path(inR,e,inR);}
 D KD;{map<vector<int>,int>S;vector<vector<int>>L{{0}};S[{0}]=0;for(size_t i=0;i<L.size();i++){auto k=L[i];map<u,set<int>>m;bool ac=false;for(int x:k){ac|=x==inR;for(auto&e:N[x])m[e.first].insert(e.second);}KD.acc.push_back(ac);KD.t.emplace_back();for(auto&q:m){vector<int>v(q.second.begin(),q.second.end());auto it=S.emplace(v,(int)L.size());if(it.second)L.push_back(v);KD.t[i].push_back({q.first,it.first->second});}}}
 D A;if(fromK)A=KD;else{A.t={{{0,1}},{{0,1}}};A.acc={0,1};}
 map<vector<U>,int>seenL;vector<vector<U>>hist;
 for(int r=1;r<=MR;r++){
  // composite nondeterministic automaton: (state of L_{r-1}, cells already claimed in the next columns by copies whose top row is r)
  unordered_map<vector<u>,int,VH>id;vector<vector<u>>st;vector<vector<pair<u,int>>>T;vector<char>ac;
  auto get=[&](vector<u>&k){auto it=id.emplace(k,(int)st.size());if(it.second)st.push_back(k);return it.first->second;};
  vector<u>s0(R,0);get(s0);
  for(size_t i=0;i<st.size();i++){if(i%4096==0&&now()>lim)die("time",r,i);if(st.size()>MX*4)die("nfa",r,st.size());vector<u>k=st[i];T.emplace_back();bool z=true;for(int j=1;j<R;j++)z&=!k[j];ac.push_back(A.acc[k[0]]&&z);
   for(auto&e:A.t[k[0]]){if(e.first&k[1])continue;vector<u>p(R+1,0);for(int j=1;j<R;j++)p[j-1]=k[j];p[0]|=e.first;
    // p[j]: claimed cells in column j from here; copies may start in this column
    function<void(size_t)>rec=[&](size_t o){if(p[0]&1){vector<u>n(R,0);n[0]=e.second;for(int j=1;j<R;j++)n[j]=p[j];int y=get(n);T[i].push_back({p[0]>>1,y});}
      for(size_t q=o;q<O.size();q++){bool ok=true;for(size_t j=0;j<O[q].size();j++)if(p[j]&O[q][j]){ok=false;break;}if(!ok)continue;for(size_t j=0;j<O[q].size();j++)p[j]|=O[q][j];rec(q+1);for(size_t j=0;j<O[q].size();j++)p[j]^=O[q][j];}};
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
  {int s=0,w=0;set<int>vs;while(true){auto it=find_if(A.t[s].begin(),A.t[s].end(),[](auto&e){return e.first==0;});if(it==A.t[s].end())break;s=it->second;w++;if(A.acc[s]){printf("RECTANGLE %d x %d\n",w,r);return 0;}if(!vs.insert(s).second)break;}}
  if(r==LOOK){ // keep only the edges that are NOT in K
   D Z;map<pair<int,int>,int>S;vector<pair<int,int>>L;auto g=[&](int a,int b){auto k=make_pair(a,b);auto it=S.emplace(k,(int)L.size());if(it.second)L.push_back(k);return it.first->second;};g(0,0);
   for(size_t i=0;i<L.size();i++){auto [a,b]=L[i];Z.acc.push_back(A.acc[a]&&!(b>=0&&KD.acc[b]));Z.t.emplace_back();for(auto&e:A.t[a]){int nb=-1;if(b>=0)for(auto&f:KD.t[b])if(f.first==e.first)nb=f.second;int t=g(e.second,nb);Z.t[i].push_back({e.first,t});}}
   A=Z;fprintf(stderr,"[outside K: %zu] ",A.t.size());}
  vector<U>sig;for(size_t i=0;i<A.t.size();i++){sig.push_back(A.acc[i]);for(auto&e:A.t[i])sig.push_back((U)e.first<<32|e.second);sig.push_back(~0ULL);}
  fprintf(stderr,"%d:%zu ",r,A.t.size());if(sig.size()<4000000){auto it=seenL.emplace(sig,r);if(!it.second&&r>LOOK&&LOOK){printf("REPEAT row=%d equals row=%d states=%zu\n",r,it.first->second,A.t.size());return 0;}}
 }
 printf("ROWS done %d states=%zu\n",MR,A.t.size());}
