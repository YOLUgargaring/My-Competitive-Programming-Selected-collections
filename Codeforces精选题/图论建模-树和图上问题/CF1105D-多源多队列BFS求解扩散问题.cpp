/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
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
    int n,m,p;
    cin>>n>>m>>p;
    vecin(int,s,p);
    vecin(string,tu,n);
    auto intu=[&](int x,int y){
        return x>=0&&x<n&&y>=0&&y<m;
    };
    queue<tri>q[10];
    vector<int>ans(p+1);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(tu[i][j]>='1'&&tu[i][j]<='9'){
                q[tu[i][j]-'0'].push({i,j,0});
                ans[tu[i][j]-'0']++;
            }
        }
    }
    while(1){
        int f=1;
        for(int i=1;i<=p;i++){
            if(!q[i].empty()) f=0;
        }
        if(f) break;
        for(int i=1;i<=p;i++){
            if(q[i].empty()) continue;
            int step=s[i-1];
            while(step--){
                if(q[i].empty()) break;
                int col=get<2>(q[i].front());
                while(!q[i].empty()&&get<2>(q[i].front())==col){
                    auto [x,y,d]=q[i].front();
                    q[i].pop();
                    for(int k=0;k<4;k++){
                        int nx=x+dx[k];
                        int ny=y+dy[k];
                        if(intu(nx,ny)&&tu[nx][ny]=='.'){
                            tu[nx][ny]=i+'0';
                            ans[i]++;
                            q[i].push({nx,ny,d+1});
                        }
                    }
                }
            }
        }
    }
    for(int i=1;i<=p;i++) cout<<ans[i]<<" ";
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