/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: CF 888 G | Problem Link: https://codeforces.com/problemset/problem/888/G  */
/* Time:  2026-07-23 16:48:56 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define Tcase 0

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
    int n;
    cin>>n;
    vecin(int,a,n);
    XTrie T;
    //完全图的边很多,不能建边 -> 普通Kruskal,Prim不适用
    //考虑将MST拆分为多个小点集之间选一条边权最小的边相连 -> 分治
    //给定两个点集V1,V2,求将这两个点集相连的最小代价,即min(x∈V1,y∈V2){x XOR y} -> 异或字典树
    //考虑按位分开点集,从最高位开始
    //从完整点集开始递归处理,当前处理到集合V,处理第b位时,点集中所有点权在b+1乃至更高位都相同
    //每次处理中,按第b位将点集分为: zero:第b位为0的点;one:第b位为1的点
    //对于zero/one集合内部的点,第b位相同,第b位异或恒为0 -> zero/one各自内部所有边权w<2^b
    //对于连接zero/one的边,点权第b位不同,第b位异或恒为1 -> 连接边的边权w>=2^b -> 所有内部边一定比连接边更早被考虑放入MST
    //所以对于当前点集的MST: zero的MST + one的MST + 连接zero和one的最小边权的边
    //a[i]<2^30,所以最高位数H为29 -> ans=solve(V,H)=solve(zero,H-1)+solve(one,H-1)+min(x∈zero,y∈one){x XOR y}
    auto solve=[&](auto&self,vector<int>&v,int b)->int {
        if(v.size()<=1||b<0) return 0;
        vector<int>zero,one;
        for(int x:v){
            if((x>>b)&1) one.push_back(x);
            else zero.push_back(x);
        }
        if(zero.empty()) return self(self,one,b-1);//zero点集为空,只在one点集找
        if(one.empty()) return self(self,zero,b-1);//one点集为空,只在zero点集找
        int res=self(self,zero,b-1)+self(self,one,b-1);
        if(zero.size()>one.size()) swap(zero,one);//用更小的点集构建字典树
        T.clear();
        for(int x:zero) T.insert(x);
        int mn=MX;
        for(int x:one) mn=min(mn,T.queryMin(x));
        return res+mn;
    };
    int ans=solve(solve,a,29);
    cout<<ans;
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