// Problem ID: Luogu P3121
// Problem Link: https://www.luogu.com.cn/problem/P3121
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define ull unsigned long long
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

class ACauto {//AC自动机-字符串多模式匹配
private:
    const static int MAXN=2e5+5;//模式串最长长度和
    const static int z=27;//字符集大小
    vector<vector<int>>node;//状态节点池,node[u][c]:状态u读入字符c后到达的状态
    vector<int>fail;//fail[u]:节点u的失配指针
    vector<int>len;//len[u]:节点u对应的模式串长度,若u不为叶节点则为0
    int tot;//非根节点数量
public:
    // 初始化自动机
    ACauto() {
        tot=0;
        node.assign(MAXN,vector<int>(z,0));
        fail.assign(MAXN,0);
        len.assign(MAXN,0);
    }

    void ReACauto() {
        for(int i=0;i<=tot;i++){
            node[i].assign(z,0);
            fail[i]=len[i]=0;
        }
        tot=0;
    }
    
    // 自动机插入字符串word
    void insert(string word) {
        int u=0;
        for(char c:word){
            int v=c-'a';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        len[u]=word.size();
    }

    // 构建自动机
    void buildAC() {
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
            for(int i=0;i<z;i++){
                if(node[u][i]){
                    fail[node[u][i]]=node[fail[u]][i];
                    q.push(node[u][i]);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }

    // 得出文本串text在从左往右删去自动机的模式串后剩下的字符串
    string queryErasePattern(string text) {
        string res;
        vector<int>state={0};//状态栈
        for(char c:text){
            int v=c-'a';
            int u=node[state.back()][v];
            res.push_back(c);
            state.push_back(u);
            if(len[u]){//匹配到模式串后回退删除答案和对应状态
                res.resize(res.size()-len[u]);
                state.resize(state.size()-len[u]);
            }
        }
        return res;
    }
};

void ktn(){
    string t;
    cin>>t;
    int n;
    cin>>n;
    ACauto ac;
    rep(i,1,n){
        string s;
        cin>>s;
        ac.insert(s);
    }
    ac.buildAC();
    string ans=ac.queryErasePattern(t);
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}