/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2600 | CLIST: NaN */
/* Problem ID: CF 896 C | Problem Link: https://codeforces.com/problemset/problem/896/C  */
/* Frist Meet Time:  2026-09-01 12:42:27 */
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define usi unsigned int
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
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
// #define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

class ChthollyTree{//珂朵莉树/颜色段均摊
private:
    struct Node{//区间节点,相同值的区间视为一个节点
        int l,r;//区间边界
        mutable int v;//区间内的值,可变
        bool operator<(const Node&o)const{return l<o.l;}
    };
    int n;//区间总长度
    set<Node>st;//节点池

    //区间分裂:将pos所在的区间[l,r]分裂为两个区间[l,pos)和[pos,r],返回右侧区间的迭代器
    set<Node>::iterator split(int pos){
        auto it=st.lower_bound({pos,0,0});
        if(it!=st.end()&&it->l==pos) return it;
        --it;
        int l=it->l,r=it->r,v=it->v;
        st.erase(it);
        st.insert({l,pos-1,v});
        return st.insert({pos,r,v}).first;//返回右侧区间的迭代器,即右侧区间左端点
    }

public:
    void build(const vector<int>&a){//对1-based原数组a构建初始珂朵莉树
        n=a.size()-1;
        int left=1;
        for(int i=1;i<=n;i++){
            if(i==n||a[i]!=a[i+1]){
                st.insert({left,i,a[i]});
                left=i+1;
            }
        }
    }

    void RangeAssign(int l,int r,int v){//区间[l,r]全赋值v
        auto itr=split(r+1),itl=split(l);//切分边界
        st.erase(itl,itr);//删除旧颜色段区间
        st.insert({l,r,v});//插入新区间
    }

    void RangeAdd(int l,int r,int v){//区间[l,r]全加v
        auto itr=split(r+1),itl=split(l);//切分边界
        for(auto it=itl;it!=itr;it++) it->v+=v;//遍历区间,加上v
    }

    int queryKth(int l,int r,int k){//查询区间[l,r]第k小值
        auto itr=split(r+1),itl=split(l);//切分边界
        vector<pair<int,int>>vec;//{值,出现次数}
        for(auto it=itl;it!=itr;it++) vec.push_back({it->v,it->r-it->l+1});//统计区间内的值及其出现次数
        sort(vec.begin(),vec.end());//按值排序
        for(auto [v,cnt]:vec){
            if(k<=cnt) return v;//第k小值在当前值的区间内
            k-=cnt;//否则减去当前值的出现次数,继续寻找
        }
        return -1;//如果k大于区间内的总元素个数,返回-1表示不存在
    }

    static int qpow(int a,int b, int p){//带模快速幂计算a^b mod p
        int res=1;
        int base=a;
        while(b){
            if(b&1){
                res%=p;
                res*=base;
                res%=p;
            }
            base%=p;
            base*=base;
            base%=p;
            b>>=1;
        }    
        return res;
    }

    int querySum(int l,int r,int p){//查询区间[l,r]的和 mod p
        auto itr=split(r+1),itl=split(l);//切分边界
        int sum=0;
        for(auto it=itl;it!=itr;it++){
            int len=it->r-it->l+1;
            sum=(sum+len*it->v)%p;//累加区间和,并取模
        }
        return sum;
    }

    int queryPowSum(int l,int r,int x,int p){//查询区间[l,r]的x次幂和 mod p
        auto itr=split(r+1),itl=split(l);//切分边界
        int sum=0;
        for(auto it=itl;it!=itr;it++){
            int len=it->r-it->l+1;
            sum=(sum+len*qpow(it->v,x,p))%p;//累加区间x次幂和,并取模
        }
        return sum;
    }
};

struct Query{
    int op;
    int l,r;
    int x,y;
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,seed,vmax;
    cin>>n>>m>>seed>>vmax;
    vector<int>a(n+1);
    vector<Query>qrs;
    auto rnd=[&]()->int {
        int ret=seed;
        seed=(seed*7+13)%1000000007;
        return ret;
    };
    auto init=[&]()->void {
        rep1(i,1,n) a[i]=rnd()%vmax+1;
        rep1(i,1,m){
            int op=rnd()%4+1;
            int l=rnd()%n+1,r=rnd()%n+1;
            if(l>r) swap(l,r);
            int x,y;
            if(op==3) x=rnd()%(r-l+1)+1;
            else x=rnd()%vmax+1;
            if(op==4) y=rnd()%vmax+1;
            qrs.push_back({op,l,r,x,y});
        }
    };
    init();
    ChthollyTree tree;
    tree.build(a);
    for(auto [op,l,r,x,y]:qrs){
        if(op==1) tree.RangeAdd(l,r,x);
        else if(op==2) tree.RangeAssign(l,r,x);
        else if(op==3) cout<<tree.queryKth(l,r,x)<<endl;
        else if(op==4) cout<<tree.queryPowSum(l,r,x,y)<<endl;
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/