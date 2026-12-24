// Compact colored band sweep (2 bits per cell, up to 3 colors). Same meaning as band.cpp, plus one extra sound cut:
// a pocket of uncovered cells that is closed off inside the band and whose size is not a multiple of the piece size is dead.
// usage: packed <strict|open> <h> <colors 2|3> <maxstates> "orients"
#include <bits/stdc++.h>
using namespace std;typedef pair<int,int>P;typedef unsigned long long U;
#ifndef WD
#define WD 4
#endif
struct K{U w[WD];bool operator==(const K&o)const{return !memcmp(w,o.w,sizeof w);}};
static U hs(const K&k){U h=0x9e3779b97f4a7c15ULL;for(int i=0;i<WD;i++){h^=k.w[i];h*=0xff51afd7ed558ccdULL;h^=h>>32;}return h;}
int main(int c,char**v){bool open=!strcmp(v[1],"open");int h=atoi(v[2]),C=atoi(v[3]);size_t mx=atoll(v[4]);
 vector<vector<P>>O;{stringstream s(v[5]);string g;while(getline(s,g,'|')){stringstream t(g);string q;vector<P>o;while(t>>q){int a,b;sscanf(q.c_str(),"%d,%d",&a,&b);o.push_back({a,b});}O.push_back(o);}}
 int n=O[0].size(),R=0;for(auto&o:O)for(auto&p:o)R=max(R,p.first+1);
 int S=(R+1)*h;if(S>WD*32){printf("TOOBIG\n");return 0;}
 struct Pl{vector<int>cell,nb;};vector<vector<Pl>>A(h);set<vector<P>>seen;
 for(auto&o:O){int H=0;for(auto&p:o)H=max(H,p.second+1);for(int Y=0;Y<(open?h:h-H+1);Y++){vector<P>q;for(auto&p:o)if(p.second+Y<h)q.push_back({p.first,p.second+Y});sort(q.begin(),q.end());int x0=q[0].first;for(auto&p:q)p.first-=x0;if(!seen.insert(q).second)continue;
  Pl a;set<int>in,nb;for(auto&p:q)in.insert((p.first+1)*h+p.second);for(auto&p:q){int x=p.first+1,y=p.second;if(x>0)nb.insert((x-1)*h+y);if(x<R)nb.insert((x+1)*h+y);if(y)nb.insert(x*h+y-1);if(y+1<h)nb.insert(x*h+y+1);}
  for(int i:in){a.cell.push_back(i);nb.erase(i);}a.nb.assign(nb.begin(),nb.end());A[q[0].second].push_back(a);}}
 size_t cap=1;while(cap<mx*3/2)cap*=2;vector<uint32_t>T(cap,0);
 K*Q=(K*)malloc(mx*sizeof(K));size_t N=0;
 auto ins=[&](const unsigned char*s){K k;memset(&k,0,sizeof k);char m[4]={0};char nx=1;for(int i=0;i<S;i++)if(s[i]){if(!m[s[i]])m[s[i]]=nx++;k.w[i>>5]|=(U)m[s[i]]<<(2*(i&31));}
  size_t i=hs(k)&(cap-1);while(T[i]){if(Q[T[i]-1]==k)return;i=(i+1)&(cap-1);}Q[N++]=k;T[i]=N;};
 unsigned char s[512]={0},t[1024];ins(s);
 vector<int>st;vector<char>vis(S);
 for(size_t q=0;q<N;q++){for(int i=0;i<S;i++)s[i]=Q[q].w[i>>5]>>(2*(i&31))&3;int row=0;while(s[h+row])row++;
  for(auto&a:A[row]){bool ok=true;for(int i:a.cell)if(s[i]){ok=false;break;}if(!ok)continue;int used=0;for(int i:a.nb)used|=1<<s[i];
   bool first=true;for(int k=1;k<=C;k++){if(used>>k&1)continue;memcpy(t,s,S);memset(t+S,0,S);for(int i:a.cell)t[i]=k;int off=0;
    if(first){first=false; // pocket test (color independent)
      fill(vis.begin(),vis.end(),0);bool dead=false;for(int z=h;z<S&&!dead;z++)if(!t[z]&&!vis[z]){bool op=false;st.assign(1,z);vis[z]=1;for(size_t e=0;e<st.size();e++){int u=st[e],x=u/h,y=u%h;if(x==R)op=true;if(open&&y==h-1)op=true;
        if(x>1&&!t[u-h]&&!vis[u-h]){vis[u-h]=1;st.push_back(u-h);}if(x<R&&!t[u+h]&&!vis[u+h]){vis[u+h]=1;st.push_back(u+h);}if(y&&!t[u-1]&&!vis[u-1]){vis[u-1]=1;st.push_back(u-1);}if(y+1<h&&!t[u+1]&&!vis[u+1]){vis[u+1]=1;st.push_back(u+1);}}
        if(!op&&st.size()%n)dead=true;}
      if(dead)break;}
    unsigned char*p=t;while(!memchr(p+h,0,h)){bool fl=true;for(int i=2*h;i<S;i++)if(p[i]){fl=false;break;}if(fl){printf("FLAT reachable states=%zu\n",N);return 0;}p+=h;}
    for(int i=0;i<h;i++)if(p[h+i])p[i]=0;
    ins(p);if(N+1>=mx){printf("LIMIT %zu (explored %zu)\n",N,q);return 0;}}}}
 printf("IMPOSSIBLE states=%zu\n",N);}
