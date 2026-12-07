/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: NaN */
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

class XTrie {
    const static int H=30;
private:
    struct Node{
        Node* child[2];//存储子节点
        //每一层代表一位,只有两个子节点0/1
        int cnt;
        Node(){
            child[0]=child[1]=nullptr;
            cnt=0;
        }
    };
    Node*root;
    
public:
    XTrie() {
        root=new Node();
    }
    void insert(int x){//插入数到异或字典树
        Node*node=root;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b]==nullptr) node->child[b]=new Node();
            node=node->child[b];
            node->cnt++;
        }
    }

    int queryMax(int x){//查询字典树中的数能和x异或结果的最大值
        Node*node=root;
        int res=0;
        for(int i=H;i>=0;i--){
            int b=(x>>i)&1;
            if(node->child[b^1]){
                res|=(1<<i);
                node=node->child[b^1];
            }
            else node=node->child[b];
        }
        return res;
    }

    int queryLess(int x,int limit){//统计字典树中有多少数与x的异或结果<limit
        Node*node=root;
        int ans=0;
        for(int i=H;i>=0;i--){
            if(!node) break;
            int xb=(x>>i)&1;
            int lb=(limit>>i)&1;
            if(lb){
                if(node->child[xb]) ans+=node->child[xb]->cnt;
                node=node->child[xb^1];
            }
            else node=node->child[xb];
        }
        return ans;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,k;
    cin>>n>>k;
    vecin(int,a,n);
    vector<int>pre(n+1);
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i-1];
    //查询有多少子数组的XORSUM>=k,子数字的XORSUM可以用异或前缀和pre表示 -> XORSUM(l->r)=pre[r]^pre[l-1]
    //即查询有多少对异或前缀和下标(i,j)满足其异或结果>=k -> 异或结果>=k的数量即为: 字典树中的总数-异或结果<k的数量
    //先构建原数组异或前缀和数组pre,再遍历pre下标,边遍历边插入字典树,防止相同下标或相反但等价下标对的影响
    XTrie T;
    int tot=0;//字典树中插入的数的总个数
    int ans=0;
    for(int x:pre){
        ans+=tot-T.queryLess(x,k);
        T.insert(x);
        tot++;
    }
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