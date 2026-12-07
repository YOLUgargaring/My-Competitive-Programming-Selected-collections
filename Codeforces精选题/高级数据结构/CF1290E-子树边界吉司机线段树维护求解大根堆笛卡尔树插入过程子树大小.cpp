/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 3300 | CLIST: 3584 */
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
#define Tcase 0

using namespace std;

class SegTreeBeats{//吉司机线段树:区间加/区间取min/激活单点/查询区间激活数/查询区间和
private:
    static constexpr i64 NINF=MN;//负无穷

    struct Node{
        i64 sum=0;//区间内已激活位置的和
        i64 mx=NINF;//区间最大值
        i64 se=NINF;//区间严格次大值
        int cnt=0;//区间已激活位置个数
        int mxcnt=0;//最大值个数
        i64 mlazy=0;//当前最大值的加法标记
        i64 lazy=0;//当前非最大值的加法标记
    };

    int n;
    vector<Node>tree;

    void pushup(int rt){
        Node &p=tree[rt];
        Node &l=tree[rt<<1];
        Node &r=tree[rt<<1|1];
        p.sum=l.sum+r.sum;
        p.cnt=l.cnt+r.cnt;
        if(l.mx==r.mx){
            p.mx=l.mx;
            p.mxcnt=l.mxcnt+r.mxcnt;
            p.se=max(l.se,r.se);
        }
        else if(l.mx>r.mx){
            p.mx=l.mx;
            p.mxcnt=l.mxcnt;
            p.se=max(l.se,r.mx);
        }
        else{
            p.mx=r.mx;
            p.mxcnt=r.mxcnt;
            p.se=max(l.mx,r.se);
        }
    }

    void apply(int rt,i64 maxAdd,i64 otherAdd){
        Node &p=tree[rt];
        if(!p.cnt) return;
        p.sum+=maxAdd*p.mxcnt+otherAdd*(p.cnt-p.mxcnt);
        p.mx+=maxAdd;
        if(p.se!=NINF) p.se+=otherAdd;
        p.mlazy+=maxAdd;
        p.lazy+=otherAdd;
    }

    void pushdown(int rt){
        i64 childMax=max(tree[rt<<1].mx,tree[rt<<1|1].mx);
        if(tree[rt<<1].mx==childMax) apply(rt<<1,tree[rt].mlazy,tree[rt].lazy);
        else apply(rt<<1,tree[rt].lazy,tree[rt].lazy);
        if(tree[rt<<1|1].mx==childMax) apply(rt<<1|1,tree[rt].mlazy,tree[rt].lazy);
        else apply(rt<<1|1,tree[rt].lazy,tree[rt].lazy);
        tree[rt].mlazy=tree[rt].lazy=0;
    }

    void rangeAdd(int rt,int l,int r,int ql,int qr,i64 value){//区间加
        if(!tree[rt].cnt) return;
        if(ql<=l&&r<=qr){
            apply(rt,value,value);
            return;
        }
        pushdown(rt);
        int md=(l+r)>>1;
        if(ql<=md) rangeAdd(rt<<1,l,md,ql,qr,value);
        if(qr>md) rangeAdd(rt<<1|1,md+1,r,ql,qr,value);
        pushup(rt);
    }

    void rangeChmin(int rt,int l,int r,int ql,int qr,i64 value){//区间取min
        if(!tree[rt].cnt||value>=tree[rt].mx) return;
        if(ql<=l&&r<=qr&&value>tree[rt].se){
            apply(rt,value-tree[rt].mx,0);
            return;
        }
        pushdown(rt);
        int md=(l+r)>>1;
        if(ql<=md) rangeChmin(rt<<1,l,md,ql,qr,value);
        if(qr>md) rangeChmin(rt<<1|1,md+1,r,ql,qr,value);
        pushup(rt);
    }

    void activate(int rt,int l,int r,int pos,i64 value){//激活单点并赋初值
        if(l==r){
            tree[rt].sum=tree[rt].mx=value;
            tree[rt].se=NINF;
            tree[rt].cnt=tree[rt].mxcnt=1;
            tree[rt].mlazy=tree[rt].lazy=0;
            return;
        }
        pushdown(rt);
        int md=(l+r)>>1;
        if(pos<=md) activate(rt<<1,l,md,pos,value);
        else activate(rt<<1|1,md+1,r,pos,value);
        pushup(rt);
    }

    int queryCount(int rt,int l,int r,int ql,int qr){//查询区间激活位置个数
        if(ql<=l&&r<=qr) return tree[rt].cnt;
        int md=(l+r)>>1,res=0;
        if(ql<=md) res+=queryCount(rt<<1,l,md,ql,qr);
        if(qr>md) res+=queryCount(rt<<1|1,md+1,r,ql,qr);
        return res;
    }

public://对外接口区
    explicit SegTreeBeats(int size):n(size),tree((size<<2)+5){}

    void rangeAdd(int l,int r,i64 value){rangeAdd(1,1,n,l,r,value);}
    void rangeChmin(int l,int r,i64 value){rangeChmin(1,1,n,l,r,value);}
    void activate(int pos,i64 value){activate(1,1,n,pos,value);}
    int queryCount(int l,int r){return queryCount(1,1,n,l,r);}
    i64 querySum(){return tree[1].sum;}
};

int n,p[150005],ans[150005];

void work(){//核心维护过程
    static int pos[150005];
    for(int i=1;i<=n;i++) pos[p[i]]=i;//最终排名设置
    SegTreeBeats seg(n);
    for(int i=1;i<=n;i++){
        int id=pos[i];//插入值i在最终排名的位置
        int cnt=0;//已激活且在id右侧的节点数
        if(id<n){
            cnt=seg.queryCount(id+1,n);//查询已激活且在i右侧的节点数
            seg.rangeAdd(id+1,n,1);//右侧旧节点排名更新
        }
        seg.activate(id,i+1);//激活最终排列的位置id,并把该位置的R[i]初值赋值为i+1
        if(id>1) seg.rangeChmin(1,id-1,i-cnt);//左侧旧节点的右侧首个更大元素更新
        ans[i]+=seg.querySum();//累加答案,加上区间所有已激活的R[u]之和,区间和维护在pushup中完成
    }
}

/*=============...solving...=============*/
void solve_by_YOLU(){
    cin>>n;
    rep1(i,1,n) cin>>p[i];
    /*
    Solution:
        对于一个长度为k的序列,序列中位置编号为1->k
        对某一位置u做如下定义:
        · L[u]:位置u左侧第一个大于a[u]的元素的位置,若左侧没有元素大于a[u],L[u]=0
        · R[u]:位置u右侧第一个大于a[u]的元素的位置,若右侧没有元素大于a[u],R[u]=k+1
        题中笛卡尔树需满足中序遍历和大根堆性质,则节点u的子树覆盖范围为: [L[u]+1,R[u]-1]
        * 节点u子树大小为: R[u]-L[u]-1
        所以对于第k轮查询,所有子树大小之和为: ANS[k]=∑(u:1->k){L[u]-R[u]-1}=∑(u:1->k){L[u]}-∑(u:1->k){R[u]}-k
        ★ 问题转化 -> 每轮插入当前最大值时,动态维护所有节点的L[u]与R[u]之和
        因为此题左右完全对称,可只维护R[u],排列翻转后再跑第二遍维护R'[u],避免吉司机线段树多写一套Chmax
        对原排列跑一遍,得到sumR[k]=∑(u:1->k){R[u]} -> 排列翻转后,节点u的右侧第一个大于a[u]的位置R'[u]与原排列L[u]满足:R'[u]=k+1-L[u]
        对于翻转后的排列,sumR'[k]=∑(u:1->k){k+1-L[u]}=k(k+1)-∑(u:1->k){L[u]},则∑(u:1->k){L[u]}=k(k+1)-sumR'[k]
        * 代入原ANS[k]的公式 -> ANS[k]=sumR[k]-(k(k+1)-sumR'[k])-k=sumR[k]+sumR'[k]-k(k+2)
        ★ 对于第i个答案ans[i]累加正向排列的sumR,反向排列的sumR' -> 第i个询问输出ans[i]-i*(i+2)作为最终答案
    Process:
        考虑一次正向work()累加sumR,维护已插入节点的R[u]
        第i轮插入的值为i,此前的值为1~i-1,新插入的节点一定为当前序列最大值
        每次插入,对于新节点左侧的旧节点,新节点一定为一个合法的右侧更大元素
        设pos[val]为这个值在最终排列中的位置,则pos[p[i]]=i;线段树按照最终排列1~n的位置建立,未插入的位置保持未激活状态
        插入值i在最终排名的位置id=pos[i],设已激活且在id右侧的节点数为cnt -> [线段树查询cnt]
        插入后当前序列含有i个节点,有cnt个节点在新节点右侧,新节点在当前序列的排名x=i-cnt
        对于在插入的新节点右侧cnt个已激活的旧节点,这些旧节点在当前序列的排名应该往右移,即+1
        对于这些右侧旧节点u:
        · 如果存在右侧第一个更大元素,那么此更大元素同样也在新节点右侧,其排名同样需+1
        · 如果右侧没有更大元素,原来的pivot为i,插入新节点后新的pivot为i+1,排名仍需+1
        * 所以新节点右侧所有已激活节点都需要R[u]=R[u]+1 -> [线段树区间加+1]
        * 插入的新节点已经是当前序列最大值,右侧不存在比它大的,所以右边界为当前序列pivot,当前R[i]=i+1 -> [线段树单点激活节点]
        插入的新节点值为i,比所有旧节点的值大,且位于所有左侧旧节点的右侧,它在当前序列的排名x又为i-cnt
        则对于这些左侧旧节点u:
        · 如果原来的第一个右侧更大元素的位置比新节点的位置更近,则R[u]显然不变
        · 如果原来的第一个右侧更大元素在新节点的后面或根本不存在,则新节点就成为了u的新的一个右侧更大元素
        * 所以对于新节点左侧的旧节点u:R[u]=min(R[u],x) -> [线段树区间取min]
        * 插入i后sumR加上所有已激活的R[u]之和 -> [线段树区间和查询] 
        ★ 查询区间激活点个数,区间加,区间单点更新,区间和查询,区间取min -> 吉司机线段树维护
        ★ 原排列跑一遍上述过程后ans[i]累加sumR[i],翻转排列再跑一遍此过程,ans[i]累加sumR'[i],最终根据公式对于每个i需要-i(i+2)
    */
    work();
    reverse(p+1,p+n+1);//翻转排列再跑一遍
    work();
    rep1(i,1,n) cout<<ans[i]-i*(i+2)<<endl;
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