/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2300 | CLIST: NaN */
/* Problem ID: CF 1980 G | Problem Link: https://codeforces.com/problemset/problem/1980/G  */
/* Time:  2026-07-24 00:18:00 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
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
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX LLONG_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 1

using namespace std;

class XTrie {
    const static int H=30;
private:
    struct Node{
        Node *child[2];//存储子节点
        //每一层代表一位,只有两个子节点0/1
        int cnt;
        Node(){
            child[0]=child[1]=nullptr;
            cnt=0;
        }
    };
    vector<Node*>pool;//动态节点池,clear()后复用已经申请的节点
    int used;
    Node *root;

    Node *newNode(){
        if(used==(int)pool.size()) pool.push_back(new Node());
        Node *node=pool[used++];
        node->child[0]=node->child[1]=nullptr;
        node->cnt=0;
        return node;
    }
    
public:
    XTrie():used(0) {
        root=newNode();
    }

    XTrie(const XTrie&)=delete;
    XTrie& operator=(const XTrie&)=delete;

    ~XTrie(){
        for(Node *node:pool) delete node;
    }

    void clear(){//逻辑清空,保留已经申请的动态节点以便复用
        used=0;
        root=newNode();
    }

    void insert(int x){//插入数到异或字典树
        Node *node=root;
        node->cnt++;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b]==nullptr) node->child[b]=newNode();
            node=node->child[b];
            node->cnt++;
        }
    }

    void erase(int x){//删除异或字典树中的一个数字(只是cnt置0,未实际删除)
        Node *node=root;
        Node *path[H+2];
        path[0]=node;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b]==nullptr||node->child[b]->cnt==0) return;
            node=node->child[b];
            path[H-i+1]=node;
        }
        for(int i=0;i<=H+1;i++) path[i]->cnt--;
    }

    int queryMax(int x){//查询字典树中的数能和x异或结果的最大值
        if(root->cnt==0) return -1;
        Node *node=root;
        int res=0;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b^1]&&node->child[b^1]->cnt){
                res|=(1LL<<i);
                node=node->child[b^1];
            }
            else node=node->child[b];
        }
        return res;
    }

    int queryMin(int x){//查询字典树中的数能和x异或结果的最小值
        if(root->cnt==0) return -1;
        Node *node=root;
        int res=0;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b]&&node->child[b]->cnt){
                node=node->child[b];
            }
            else{
                res|=(1LL<<i);
                node=node->child[b^1];
            }
        }
        return res;
    }

    int queryLess(int x,int limit){//统计字典树中有多少数与x的异或结果<limit
        Node *node=root;
        int ans=0;
        for(int i=H;i>=0;i--){
            if(!node) break;
            int xb=(x>>i)&1;
            int lb=(limit>>i)&1;
            if(lb){
                if(node->child[xb]&&node->child[xb]->cnt) ans+=node->child[xb]->cnt;
                node=node->child[xb^1];
            }
            else node=node->child[xb];
        }
        return ans;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vector<vector<pii>>tr(n+1);
    rep0(i,1,n){
        int u,v,w;
        cin>>u>>v>>w;
        tr[u].push_back({v,w});
        tr[v].push_back({u,w});
    }
    //设pre[u]:原树中根节点1到u的路径异或和;设col[u]:根节点1到u的路径上边数的奇偶性,同时也代表节点的颜色0/1
    //树上(u,v)的异或路径pathXOR(u,v)=pre[u] XOR pre[v]
    //图中所有边权被同时异或同一个值 -> 不需要维护边权,维护累计异或的总值fix
    //u<->v的路径上有m条边: 若m为奇数,pathXOR(u,v)=pre[u] XOR pre[v] XOR fix;若m为偶数,pathXOR(u,v)=pre[u] XOR pre[v]
    //对于路径u<->v: 若col[u]=col[v],m为偶数;若col[u]≠col[v],m为奇数
    //所以pathXOR(u,v):= pre[u] XOR pre[v] XOR fix,(col[u]≠col[v]);pre[u] XOR pre[v],(col[u]=col[v])
    //对于u<->v,加入一条权值为x的新边后,树上的环为且唯一为:路径u<->v + 新边x
    //则环上边权异或和W为: x XOR pathXOR(u,v)
    //W:= (x XOR pre[v] XOR fix) XOR pre[u],(col[u]≠col[v]);(x XOR pre[v]) XOR pre[u],(col[u]=col[v])
    //对于第二种查询的v,x,(x XOR pre[v] XOR fix)或(x XOR pre[v])是固定的,只需找pre[u]与之异或和最大 -> 字典树`queryMax`
    //为树上两种颜色各建字典树 -> 根据颜色插入pre[u],即`T[col[u]].insert(pre[u])`
    //对于第二种查询v,x,设v的颜色col[v]为c: 
    //若选的u与v同色,需排除v本身(删除字典树的pre[v]),查询`T[c].queryMax(x^pre[v])`
    //若选的u与v异色,查询`T[c^1].queryMax(x^pre[v]^fix)`
    //两种情况取最大值即为每次查询的答案
    vector<int>pre(n+1);//pre[u]:原树中根节点1到u的路径异或和
    vector<int>col(n+1);//col[u]:根节点1到u的路径上边数的奇偶性
    vector<int>fa(n+1);
    auto dfs=[&](auto&self,int u)->void {//dfs树计算pre和col
        for(auto[v,w]:tr[u]){
            if(v==fa[u]) continue;
            fa[v]=u;
            col[v]=col[u]^1;
            pre[v]=pre[u]^w;
            self(self,v);
        }
    };
    dfs(dfs,1);
    XTrie T[2];
    rep1(u,1,n) T[col[u]].insert(pre[u]);
    int fixs=0;//累计的全局边权异或修改异或和
    while(m--){
        char op;
        cin>>op;
        if(op=='^'){
            int y;
            cin>>y;
            fixs^=y;
        }
        else if(op=='?'){
            int v,x;
            cin>>v>>x;
            int ans=0;
            int c=col[v];
            T[c].erase(pre[v]);
            ans=max(ans,T[c].queryMax(x^pre[v]));
            T[c].insert(pre[v]);
            ans=max(ans,T[c^1].queryMax(x^pre[v]^fixs));
            cout<<ans<<" ";
        }
    }
    cout<<endl;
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