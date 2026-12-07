/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2500 | CLIST: 2545 */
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

constexpr int MAXN=1e5+10;
constexpr int z=26;
int qk[MAXN];
int ql[MAXN];
int qnd[MAXN];

class ACauto {
public:
    int node[MAXN][z];
    int fail[MAXN];
    int last[MAXN];//fail树上最近的结尾节点
    bool end[MAXN];//该点是否为某模式串结尾
    int tot;      
    vector<int>pos[MAXN];//每个结尾节点在主串中出现的所有结束位置
    void CrAcauto() {
        tot=0;
        memset(node,0,sizeof(node));
        memset(fail,0,sizeof(fail));
        memset(last,0,sizeof(last));
        memset(end,0,sizeof(end));
    }
    int insert(string word) {
        int u=0;
        for(char c:word){
            int v=c-'a';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        end[u]=true;
        return u;
    }
    void build() {
        queue<int>q;
        for(int i=0;i<z;i++){
            if(node[0][i]){
                fail[node[0][i]]=0;
                last[node[0][i]]=0;
                q.push(node[0][i]);
            }
        }
        while(!q.empty()){
            int u=q.front();
            q.pop();
            for(int i=0;i<z;i++){
                int v=node[u][i];
                if(v){
                    fail[v]=node[fail[u]][i];
                    last[v]=end[fail[v]]?fail[v]:last[fail[v]];
                    q.push(v);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }
    void match(string text) {
        int u=0;
        int i=0;
        for(char c:text){
            int v=c-'a';
            u=node[u][v];
            int tmp=end[u]?u:last[u];
            while(tmp>0){
                pos[tmp].push_back(i);
                tmp=last[tmp];
            }
            i++;
        }
    }
};

ACauto ac;

/*=============...solving...=============*/
void solve(){
    string s;
    cin>>s;
    int n;
    cin>>n;
    ac.CrAcauto();
    for(int i=1;i<=n;i++){
        cin>>qk[i];
        string t;
        cin>>t;
        ql[i]=t.size();
        qnd[i]=ac.insert(t);
    }
    ac.build();
    ac.match(s);
    for(int i=1;i<=n;i++){
        int u=qnd[i];
        int k=qk[i];
        int l=ql[i];
        if(ac.pos[u].size()<k) cout<<-1<<endl;
        else{
            int ans=MX;
            for(int j=0;j+k-1<ac.pos[u].size();j++){
                int endp=ac.pos[u][j+k-1];
                int stap=ac.pos[u][j]-l+1;
                ans=min(ans,endp-stap+1);
            }
            cout<<ans<<endl;
        }
    }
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