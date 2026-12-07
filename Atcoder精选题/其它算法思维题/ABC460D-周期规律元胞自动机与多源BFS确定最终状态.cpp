/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1200 | CLIST: NaN */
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

int dx[8]={1,0,-1,0,1,1,-1,-1};
int dy[8]={0,1,0,-1,1,-1,1,-1};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vecin(string,tu,n);
    vector<string>tmp(n,string(m,'.'));
    auto intu=[&](int x,int y){
        return x>=0&&x<n&&y>=0&&y<m;
    };
    //对于每个'.',距离其最近的'#'的切比雪夫距离为奇数,最终态为'.',为偶数则为'#'
    //对于每个'#',周围没有'.'则无法变回'#'
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(tu[i][j]=='#'){
                for(int k=0;k<8;k++){
                    int x=i+dx[k];
                    int y=j+dy[k];
                    if(intu(x,y)&&tu[x][y]=='.') tmp[x][y]='#';
                }
            }
        }
    }
    tu=move(tmp);
    int inf=1e10+10;//偶数无穷大
    vector<vector<int>>ftu(n,vector<int>(m,inf));
    queue<pii>q;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(tu[i][j]=='#'){
                ftu[i][j]=0;
                q.push({i,j});
            }
        }
    }
    while(!q.empty()){//多源BFS
        auto [x,y]=q.front();
        q.pop();
        for(int k=0;k<8;k++){
            int nx=x+dx[k];
            int ny=y+dy[k];
            if(intu(nx,ny)&&ftu[nx][ny]==inf){
                ftu[nx][ny]=ftu[x][y]+1;
                q.push({nx,ny});
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            (ftu[i][j]&1)?cout<<'#':cout<<'.';
        }
        cout<<endl;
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