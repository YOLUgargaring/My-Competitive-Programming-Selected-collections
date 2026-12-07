/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define prque priority_queue
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

int dx[4]={1,0,-1,0};
int dy[4]={0,1,0,-1};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,t;
    cin>>n>>m>>t;
    vecin(string,tu,n);
    auto intu=[&](int x,int y){
        return x>=0&&x<n&&y>=0&&y<m;
    };
    int inf=1e18+10;
    vector<vector<int>>dis(n,vector<int>(m,inf));//每个点距离振荡源的曼哈顿距离,振荡源:原图四领域内有相同颜色的点
    queue<pii>q;
    for(int i=0;i<n;i++){//找所有振荡源
        for(int j=0;j<m;j++){
            bool f=0;
            for(int k=0;k<4;k++){
                int nx=i+dx[k];
                int ny=j+dy[k];
                if(intu(nx,ny)&&tu[nx][ny]==tu[i][j]){
                    f=1;
                    break;
                }
            }
            if(f){
                dis[i][j]=0;
                q.push({i,j});
            }
        }
    }
    while(!q.empty()){//多源BFS
        auto [x,y]=q.front();
        q.pop();
        for(int k=0;k<4;k++){
            int nx=x+dx[k];
            int ny=y+dy[k];
            if(intu(nx,ny)&&dis[nx][ny]==inf){
                dis[nx][ny]=dis[x][y]+1;
                q.push({nx,ny});
            }
        }
    }
    while(t--){
        int x,y,p;
        cin>>x>>y>>p;
        x--;
        y--;
        if(dis[x][y]==inf||p<=dis[x][y]){
            cout<<tu[x][y]<<endl;
        }
        else{
            int ans=tu[x][y]-'0';
            ans^=((p-dis[x][y])&1);
            cout<<ans<<endl;
        }
    }
}
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);

    int T=1;

    if(Tcase) cin>>T;

    while(T--) solve_by_YOLU();

    return 0;
}
/*Coding by YOLU_gargaring*/