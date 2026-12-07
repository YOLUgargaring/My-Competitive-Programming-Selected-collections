/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
/* Problem ID: CF 1638 E | Problem Link: https://codeforces.com/problemset/problem/1638/E  */
/* Frist Meet Time:  2026-09-02 12:25:13 */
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
        Node(int l,int r=-1,int v=0){
            this->l=l;
            this->r=r;
            this->v=v;
        }
        bool operator<(const Node&o)const{return l<o.l;}
    };
    int n;//区间总长度
    int t=-1;//不同值个数上限
    set<Node>st;//节点池

public:
    //区间分裂:将pos所在的区间[l,r]分裂为两个区间[l,pos)和[pos,r],返回右侧区间的迭代器
    set<Node>::iterator split(int pos){
        if(pos>n) return st.end();
        auto it=st.lower_bound(Node(pos,0,0));
        if(it!=st.end()&&it->l==pos) return it;
        --it;
        int l=it->l,r=it->r,v=it->v;
        st.erase(it);
        st.insert(Node(l,pos-1,v));
        return st.insert(Node(pos,r,v)).first;//返回右侧区间的迭代器,即右侧区间左端点
    }

    set<Node>::iterator getNode(int pos){//获取pos所在的区间节点
        auto it=st.lower_bound(Node(pos,0,0));
        if(it!=st.end()&&it->l==pos) return it;
        --it;
        return it;
    }

    void build(const vector<int>&a){//对1-based原数组a构建初始珂朵莉树
        n=a.size()-1;
        int left=1;
        for(int i=1;i<=n;i++){
            if(i==n||a[i]!=a[i+1]){
                st.insert(Node(left,i,a[i]));
                left=i+1;
            }
        }
    }

    void init(int n,int v){//对长度为n的区间初始化为值v
        this->n=n;
        st.clear();
        st.insert(Node(1,n,v));
    }

    void setDifferentLimit(int limit){//设置不同值个数上限,用于优化queryDifferent
        t=limit;
    }

    void RangeAssign(int l,int r,int v){//区间[l,r]全赋值v
        auto itr=split(r+1),itl=split(l);//切分边界
        st.erase(itl,itr);//删除旧颜色段区间
        st.insert(Node(l,r,v));//插入新区间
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

    int querySum(int l,int r,int p){//查询区间[l,r]的和 mod p,p=-1表示不取模
        auto itr=split(r+1),itl=split(l);//切分边界
        int sum=0;
        for(auto it=itl;it!=itr;it++){
            int len=it->r-it->l+1;
            sum=(sum+len*it->v);//累加区间和
            if(p!=-1) sum%=p;//取模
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

    int queryDifferent(int l,int r){//查询区间[l,r]的不同值个数
        auto itr=split(r+1),itl=split(l);//切分边界
        bitset<60>bs;//使用位集记录不同值
        for(auto it=itl;it!=itr;it++){
            bs.set(it->v);
            if(bs.count()==t) return t;
        }
        return bs.count();//返回不同值个数
    }

    //查询区间[l,r]中值为v的个数并对区间[l,r]进行assign,w为-1则只查询而不进行assign
    int queryCount(int l,int r,int v,int w){
        auto itr=split(r+1),itl=split(l);//切分边界
        int cnt=0;
        for(auto it=itl;it!=itr;it++){
            if(it->v==v) cnt+=it->r-it->l+1;//累加值为v的区间长度
        }
        if(w==-1) return cnt;
        st.erase(itl,itr);//删除旧颜色段区间
        st.insert(Node(l,r,w));//插入新区间
        return cnt;
    }
};

struct SegTree{//懒标记线段树(区间加,查询区间和)
    struct node{
        int data=0;
        int lazy=0;//懒标记
    };
    int n;
    vector<node>tree;
    SegTree(int n):n(n),tree((n+1)<<2){}

    void buildS(vector<int>&data,vector<node>&tree,int root,int l,int r){
        if(l==r){
            tree[root].data=data[l];//递归至叶节点终止
            return;
        }
        int m=l+(r-l)/2;
        buildS(data,tree,2*root,l,m);//左子树
        buildS(data,tree,2*root+1,m+1,r);//右子树
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void buildS(vector<int>&data){buildS(data,tree,1,1,n);}//对外接口,无需传入根节点和区间

    void pushdown(vector<node>&tree,int root,int l,int r){//注：区间和问题懒标记累加，区间覆盖问题懒标记直接赋值
        if(tree[root].lazy!=0){//当前节点懒标记大于0，代表左右俩节点未更新，下放懒标记至子树根节点的值和懒标记值
            int m=l+(r-l)/2;
            tree[2*root].data+=tree[root].lazy*(m-l+1);//查询区间和功能需乘以区间长度
            tree[2*root].lazy+=tree[root].lazy;
            tree[2*root+1].data+=tree[root].lazy*(r-m);
            tree[2*root+1].lazy+=tree[root].lazy;
            tree[root].lazy=0;//下放后自身懒标记清零
        }
    }

    int query(vector<node>&tree,int root,int l,int r,int ql,int qr){
        if(ql>r||qr<l) return 0;
        if(ql<=l&&qr>=r) return tree[root].data;//当前区间包含于查询区间，返回结果
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        int lS=query(tree,2*root,l,m,ql,qr);//查询左子树待求值
        int rS=query(tree,2*root+1,m+1,r,ql,qr);//查询右子树待求值
        return lS+rS;//返回左右子树的元素值之和, 根据求区间和或区间最值可进行修改
    }
    int query(int ql,int qr){return query(tree,1,1,n,ql,qr);}//对外接口

    void update1(vector<node>&tree,int root,int l,int r,int p,int v){//单点更新
        if(l==r){
            tree[root].data=v;
            tree[root].lazy=0;
            return;
        }
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        if(p<=m) update1(tree,2*root,l,m,p,v);
        else update1(tree,2*root+1,m+1,r,p,v);
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void update1(int p,int v){update1(tree,1,1,n,p,v);}//对外接口

    void updateR(vector<node>&tree,int root,int l,int r,int ul,int ur,int v){
        if(ul>r||ur<l) return;
        if(ul<=l&&ur>=r){
            tree[root].data+=v*(r-l+1);//查询和的功能需乘以区间长度
            tree[root].lazy+=v;
            return;
        }
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        updateR(tree,2*root,l,m,ul,ur,v);
        updateR(tree,2*root+1,m+1,r,ul,ur,v);
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void updateR(int ul,int ur,int v){updateR(tree,1,1,n,ul,ur,v);}//对外接口
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,q;
    cin>>n>>q;
    //对于操作1的连续段染色,采用ODT维护
    //对于操作2的同色元素加同值,考虑对每种颜色i维护一个tag[i],表示颜色i加的值为多少,操作2只需修改tag[i]
    //对于操作3的单点查询,第i个元素的值即为a[i]+tag[color[i]],其中color[i]为第i个元素的颜色
    //进行操作1后,若区间内某元素原来的颜色为c,新颜色为c',该元素需加上tag[c]再减去tag[c']以保证操作2的延迟修改与操作3的单点查询正确
    //对于操作1和操作3,需额外维护一颗线段树进行区间加和单点查询
    ChthollyTree odt;
    odt.init(n,1);//初始颜色为1
    vector<int>tag(n+1,0);//tag[i]表示颜色i加的值为多少
    SegTree seg(n);
    auto getag=[&](int p)->int {//a[p]的tag[color[p]]值
        auto it=odt.getNode(p);
        return tag[it->v];
    };
    while(q--){
        string op;
        int l,r,c,x,p;
        cin>>op;
        if(op=="Color"){
            cin>>l>>r>>c;
            auto itr=odt.split(r+1),itl=odt.split(l);
            for(auto it=itl;it!=itr;it++){
                int oldc=it->v;
                int len=it->r-it->l+1;
                seg.updateR(it->l,it->r,tag[oldc]-tag[c]);//将区间内的元素加上tag[oldc]再减去tag[c]
            }
            odt.RangeAssign(l,r,c);
        }
        else if(op=="Add"){
            cin>>c>>x;
            tag[c]+=x;
        }
        else if(op=="Query"){
            cin>>p;
            cout<<seg.query(p,p)+getag(p)<<endl;
        }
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