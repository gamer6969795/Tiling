// Colored band sweep. band <mode strict|open> <h> <colors> <maxstates> "orients"
// Rows 0..h-1. strict: hard wall at both. open: copies may leave past row h-1 (cells outside ignored).
// left wall at column 0. BFS over states by first empty cell (column-major). Reports whether a flat end is reachable.
#include <bits/stdc++.h>
using namespace std; typedef pair<int,int> P;
int main(int c,char**v){ bool open=!strcmp(v[1],"open");int h=atoi(v[2]),K=atoi(v[3]);size_t mx=atoll(v[4]);
 vector<vector<P>> O;{stringstream s(v[5]);string g;while(getline(s,g,'|')){stringstream t(g);string q;vector<P>o;while(t>>q){int a,b;sscanf(q.c_str(),"%d,%d",&a,&b);o.push_back({a,b});}O.push_back(o);}}
 int R=0;for(auto&o:O)for(auto&p:o)R=max(R,p.first+1);
 // placements relative to column: for anchor row y: list of band cells sorted column major (dx,row), first is anchor
 vector<vector<vector<P>>> A(h);
 set<vector<P>> seen;
 for(auto&o:O){int H=0;for(auto&p:o)H=max(H,p.second+1);
  for(int Y=0;Y<(open?h:h-H+1);Y++){vector<P>q;for(auto&p:o)if(p.second+Y<h)q.push_back({p.first,p.second+Y});sort(q.begin(),q.end());int x0=q[0].first;for(auto&p:q)p.first-=x0;
   // in open mode part left of band-visible portion could cross left wall: relaxation, fine
   if(K==1||1){ if(!seen.insert(q).second) continue;} A[q[0].second].push_back(q);}}
 // state string: columns -1..R-1 , (R+1)*h chars; col -1 only matters
 int S=(R+1)*h; string st(S,0);for(int i=0;i<h;i++)st[i]=K==1?1:9; // 9=wall
 unordered_set<string> vis;deque<string>q;q.push_back(st);vis.insert(st);
 auto norm=[&](string&s){ if(K==1){for(int i=0;i<h;i++)s[i]=1;for(auto&ch:s)if(ch)ch=1;return;} char m[10]={0};m[9]=9;char n=1;
   for(auto&ch:s)if(ch){if(!m[(int)ch])m[(int)ch]=n++;ch=m[(int)ch];}};
 bool flat=false;size_t n=0;
 while(!q.empty()){string s=q.front();q.pop_front();n++; int row=0;while(s[h+row])row++;
  for(auto&a:A[row]){bool ok=true;for(auto&p:a)if(s[(p.first+1)*h+p.second]){ok=false;break;} if(!ok)continue;
   for(int k=1;k<=K;k++){ if(K>1){bool g=true;for(auto&p:a){int x=p.first+1,y=p.second;
       if(s[(x-1)*h+y]==k||(x<R&&s[(x+1)*h+y]==k)||(y&&s[x*h+y-1]==k)||(y+1<h&&s[x*h+y+1]==k)){g=false;break;}}if(!g)continue;}
     string t=s;for(auto&p:a)t[(p.first+1)*h+p.second]=k;
     while(memchr(t.data()+h,0,h)==nullptr){ // shift column; relevant: colors in col -1 next to filled col 0 no longer matter
       bool fl=true;for(int i=2*h;i<S;i++)if(t[i]){fl=false;break;}
       if(fl){flat=true;}
       t=t.substr(h)+string(h,0); if(fl)break; }
     if(flat){printf("FLAT reachable states=%zu\n",vis.size());return 0;}
     // forget col -1 cells next to filled cells
     for(int i=0;i<h;i++)if(t[h+i]&&K>1)t[i]=9;
     norm(t); if(vis.insert(t).second)q.push_back(t);
     if(vis.size()>mx){printf("LIMIT\n");return 0;}
   }}}
 printf("IMPOSSIBLE states=%zu\n",vis.size());}
