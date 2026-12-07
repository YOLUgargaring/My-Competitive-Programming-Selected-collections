/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1200 | CLIST: NaN */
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

/*=============...solving...=============*/
void solve(){
    int n,m,x1,y1,x2,y2;
    cin>>n>>m>>x1>>y1>>x2>>y2;
    x1--,x2--,y1--,y2--;
    vector<vector<char>>tu(n,vector<char>(m));
    for(int i=0;i<n;i++){
        string s;
        cin>>s;
        for(int j=0;j<m;j++) tu[i][j]=s[j];
    }
    deque<pii>dq;
    vector<vector<int>>dis(n,vector<int>(m,MX));
    dq.emplace_back(x1,y1);
    dis[x1][y1]=0;
    while(!dq.empty()){
        auto [x,y]=dq.front();
        dq.pop_front();
        for(int i=0;i<4;i++){
            int tx=x+dx[i];
            int ty=y+dy[i];
            if(tx<0||tx>=n||ty<0||ty>=m||tu[tx][ty]=='#') continue;
            if(dis[x][y]<dis[tx][ty]){
                dis[tx][ty]=dis[x][y];
                dq.emplace_front(tx,ty);
            }
        }
        for(int i=-2;i<=2;i++){
            for(int j=-2;j<=2;j++){
                int tx=x+i;
                int ty=y+j;
                if(tx<0||tx>=n||ty<0||ty>=m||tu[tx][ty]=='#') continue;
                if(dis[x][y]+1<dis[tx][ty]){
                    dis[tx][ty]=dis[x][y]+1;
                    dq.emplace_back(tx,ty);
                }
            }
        }
    }
    dis[x2][y2]==MX?cout<<-1:cout<<dis[x2][y2];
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