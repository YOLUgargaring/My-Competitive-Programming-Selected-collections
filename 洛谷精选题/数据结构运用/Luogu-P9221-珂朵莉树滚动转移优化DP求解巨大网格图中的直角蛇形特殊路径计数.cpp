/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P9221 | Problem Link: https://www.luogu.com.cn/problem/P9221  */
/* Frist Meet Time:  2026-09-01 20:17:45 */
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
        bool operator<(const Node&o)const{return l<o.l;}
    };
    int n;//区间总长度
    int t=-1;//不同值个数上限
    set<Node>st;//节点池

    //区间分裂:将pos所在的区间[l,r]分裂为两个区间[l,pos)和[pos,r],返回右侧区间的迭代器
    set<Node>::iterator split(int pos){
        if(pos>n) return st.end();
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

    void init(int n,int v){//对长度为n的区间初始化为值v
        this->n=n;
        st.clear();
        st.insert({1,n,v});
    }

    void setDifferentLimit(int limit){//设置不同值个数上限,用于优化queryDifferent
        t=limit;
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
        st.insert({l,r,w});//插入新区间
        return cnt;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,q;
    cin>>n>>m>>q;
    vector<pii>ban(q);
    rep0(i,0,q) cin>>ban[i].fr>>ban[i].sc;
    //设dp[i][j]为直角蛇在第i行第j列时能向上离开的合法方案数,dp[0][]=1,若(i,j)处为障碍则dp[i][j]=0
    //对于第i行的一个连续无障碍区间[l,r],若j∈[l,r],则dp[i][j]=∑(k:l->r){dp[i-1][k]}
    //进入当前行的位置为k,离开当前行的位置为j时只要k,j位于同一段无障碍区间,就存在唯一一条水平移动路径
    //所以对于一个无障碍区间,新的DP值在整个区间内都相同,可采用珂朵莉树维护
    //对于有障碍行的转移,设当前障碍行的纵坐标集合为y[],该行被分为[1,y[1]-1],[y[1]+1,y[2]-1]...[y[k]+1,m]多段无障碍区间
    //对于每段无障碍区间[l,r],新的DP值为∑(k:l->r){dp[i-1][k]},并将该值赋给区间[l,r]
    //用珂朵莉树滚动转移,即为求区间和sum(l,r),[l,r]=sum(l,r),对障碍点[y[i],y[i]]=0
    //对于无障碍行,此行所有位置的DP值都为上一行DP值之和S=∑(i:1->m){dp[i-1][j]},整个珂朵莉树压为[1,m]=S
    //对于连续p行无障碍行,则整个珂朵莉树压为[1,m]=S×m^(p-1)
    //对于最后一段连续p行无障碍行,答案的总方案数为S×m^p
    sort(all(ban));
    ChthollyTree odt;
    odt.init(m,1);//初始化第0行的DP值为1
    int last=0;//上一次处理的行
    int i=0;
    while(i<q){
        int cur=ban[i].fr;
        int p=cur-last-1;//连续无障碍行数
        if(p>0){
            int S=odt.querySum(1,m,mod);
            int val=S*odt.qpow(m,p-1,mod)%mod;
            odt.RangeAssign(1,m,val);
        }
        vector<int>y;
        while(i<q&&ban[i].fr==cur) y.push_back(ban[i++].sc);
        y.push_back(m+1);
        int l=1;
        for(int j=0;j<y.size();j++){
            int r=y[j]-1;
            if(l<=r){
                int val=odt.querySum(l,r,mod);
                odt.RangeAssign(l,r,val);
            }
            if(y[j]<=m) odt.RangeAssign(y[j],y[j],0);//障碍点赋值为0
            l=y[j]+1;
        }
        int val=odt.querySum(y.back()+1,m,mod);
        odt.RangeAssign(y.back()+1,m,val);//处理最后一段无障碍区间
        last=cur;
    }
    int tail=n-last;//最后一段连续无障碍行数
    int S=odt.querySum(1,m,mod);
    int ans=S*odt.qpow(m,tail,mod)%mod;
    cout<<ans<<endl;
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