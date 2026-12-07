/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1000 | CLIST: 983 */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

int dx[4]={0,0,1,-1};
int dy[4]={1,-1,0,0};
char dir[4]={'R','L','D','U'};//1

/*=============...solving...=============*/
void solve(){
    int h,w;
    cin>>h>>w;
    vector<string>tu(h);
    vector rtu(h,vector(w,vector<int>(4,-1)));//[x][y][v]: x行y列,v: ↑ ↓ ← → 四方向
    for(int i=0;i<h;i++) cin>>tu[i];
    queue<tri>q;
    auto push=[&](int x,int y,int v,int nv)->void{
        if(rtu[x][y][v]!=-1) return;
        rtu[x][y][v]=nv;
        q.emplace(x,y,v);
    };
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            if(tu[i][j]=='S'){
                for(int k=0;k<4;k++) push(i,j,k,9);//在起点放一个异常方向
            }
        }
    }
    string ans="";
    while(!q.empty()){
        auto[x,y,v]=q.front();
        q.pop();
        if(tu[x][y]=='G'){
            cout<<"Yes"<<endl;
            while(rtu[x][y][v]!=9){//从终点反向求出路径
                ans+=dir[v];
                int tv=rtu[x][y][v];
                x-=dx[v];
                y-=dy[v];
                v=tv;
            }
            reverse(all(ans));
            cout<<ans;
            return;
        }
        for(int i=0;i<4;i++){
            if(tu[x][y]=='o'&&v!=i) continue;
            if(tu[x][y]=='x'&&v==i) continue;
            int tx=x+dx[i];
            int ty=y+dy[i];
            if(tx<0||tx>=h||ty<0||ty>=w||tu[tx][ty]=='#') continue;
            push(tx,ty,i,v);
        }
    }
    cout<<"No"<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    //cin>>T;
	  T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/