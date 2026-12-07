/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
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
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define coutfix(x) fixed<<setprecision(x)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

constexpr int N=110;
constexpr int z=26;
int sz;

struct Matrix{
    int a[N][N];
    Matrix(){
        memset(a,0,sizeof(a));
    }
    Matrix operator*(const Matrix &b)const{
        Matrix res;
        for(int i=1;i<=sz;i++){
            for(int k=1;k<=sz;k++){
                if(a[i][k]==0) continue;
                for(int j=1;j<=sz;j++){
                    res.a[i][j]=(res.a[i][j]+a[i][k]*b.a[k][j])%mod;
                }
            }
        }
        return res;
    }//矩阵乘法核心
};

Matrix I(){
    Matrix res;
    for(int i=1;i<=sz;i++) res.a[i][i]=1;
    return res;
}//单位矩阵初始化

Matrix qpow(Matrix base,int b){
    Matrix ans=I();
    while(b){
        if(b&1){
            ans=ans*base;
        }
        base=base*base;
        b>>=1;
    }
    return ans;
}//矩阵快速幂

class ACauto {
private:
    int node[N][z];
    int fail[N];
    int end[N];
public:
    int tot;           
    ACauto(){
        tot=0;
        memset(node,0,sizeof(node));
        memset(fail,0,sizeof(fail));
        memset(end,0,sizeof(end));
    }
    void insert(string word){
        int u=0;
        for(char c:word){
            int v=c-'a';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        end[u]=1;
    }
    void build(){
        queue<int>q;
        for(int i=0;i<z;i++){
            if(node[0][i]){
                fail[node[0][i]]=0;
                q.push(node[0][i]);
            }
        }
        while(!q.empty()){
            int u=q.front();
            q.pop();
            end[u]|=end[fail[u]];
            for(int i=0;i<z;i++){
                if(node[u][i]){
                    fail[node[u][i]]=node[fail[u]][i];
                    q.push(node[u][i]);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }
    Matrix ACmatrix() {
        Matrix res;
        sz=tot+1; 
        for(int i=0;i<=tot;i++){
            if(end[i]) continue;
            for(int c=0;c<z;c++){
                int v=node[i][c];
                if(!end[v]){
                    res.a[i+1][v+1]++;
                }
            }
        }
        return res;
    }
};

ACauto ac;

/*=============...solving...=============*/
void solve(){
    int n,k;
    cin>>n>>k;
    for(int i=0;i<k;i++){
        string s;
        cin>>s;
        ac.insert(s);
    }
    ac.build();
    Matrix A=ac.ACmatrix();
    Matrix ANS=qpow(A,n);
    int ans=0;
    for(int i=1;i<=sz;i++){
        ans=(ans+ANS.a[1][i])%mod;
    }
    cout<<ans<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/