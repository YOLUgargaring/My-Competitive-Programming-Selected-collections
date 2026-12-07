/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
/* Problem ID: CF 1895 D | Problem Link: https://codeforces.com/problemset/problem/1895/D  */
/* Time:  2026-07-24 15:02:41 */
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
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    //b[1] XOR b[2]=a[1],b[2] XOR b[3]=a[2],...,b[j] XOR b[j+1]=a[j] -> b[1] XOR b[j+1]=XORSUM(i:i->j){a[j]}
    //定义pre[j]=XORSUM(i:i->j){a[j]} -> b[j+1]=b[1] XOR pre[j] -> b[1]确定,整个排列b确定 -> find b[1]
    //b[]中的所有元素需<n,即max{b[]}<n -> b[1]确定后所有数都确定,则pre[]中和b[1]异或得出的b[]中的其它元素都需要<n
    //b[]只能取0~n-1,则将pre[]中的结果插入01Tire -> 枚举i:0->n-1,当i与01Tire中的数异或结果最大值小于n时,当前i满足条件,b[1]取当前i
    vector<int>pre(n+1);
    rep1(i,1,n) pre[i]=pre[i-1]^a[i];
    XTrie T;
    rep1(i,1,n) T.insert(pre[i]);
    int b1;
    rep0(i,0,n){
        if(T.queryMax(i)<n){
            b1=i;
            break;
        }
    }
    cout<<b1<<" ";
    rep0(i,1,n) cout<<(b1^pre[i])<<" ";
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