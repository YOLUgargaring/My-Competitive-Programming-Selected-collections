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
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

constexpr int N=2e5+10;

//Lazy Segment Tree↓
struct node{
    int mn;
    int lz;
}tr[N<<2];

void pushdown(int rt){
    if(tr[rt].lz==0) return;
    tr[rt<<1].mn+=tr[rt].lz;
    tr[rt<<1|1].mn+=tr[rt].lz;
    tr[rt<<1].lz+=tr[rt].lz;
    tr[rt<<1|1].lz+=tr[rt].lz;
    tr[rt].lz=0;
}

void update1(int rt,int l,int r,int p,int v){
    if(l==r){
        tr[rt].mn=v;
        tr[rt].lz=0;
        return;
    }
    pushdown(rt);
    int mid=(l+r)>>1;
    if(p<=mid) update1(rt<<1,l,mid,p,v);
    else update1(rt<<1|1,mid+1,r,p,v);
    tr[rt].mn=min(tr[rt<<1].mn,tr[rt<<1|1].mn);
}

void updateR(int rt,int l,int r,int ql,int qr,int v){
    if(ql>r||qr<l) return;
    if(ql<=l&&r<=qr){
        tr[rt].mn+=v;
        tr[rt].lz+=v;
        return;
    }
    pushdown(rt);
    int mid=(l+r)>>1;
    updateR(rt<<1,l,mid,ql,qr,v);
    updateR(rt<<1|1,mid+1,r,ql,qr,v);
    tr[rt].mn=min(tr[rt<<1].mn,tr[rt<<1|1].mn);
}

int query(int rt,int l,int r,int ql,int qr){
    if(ql>r||qr<l) return MX;
    if(ql<=l&&r<=qr) return tr[rt].mn;
    pushdown(rt);
    int mid=(l+r)>>1;
    return min(query(rt<<1,l,mid,ql,qr),query(rt<<1|1,mid+1,r,ql,qr));
}

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    vector<int>a(n);
    for(int &x:a) cin>>x;
    //f[c]=max(mex(c[1...m])) => 求出当前c[1...i]能构造出的最大mex
    //x通过取模变为任意y,需要x>=2y+1,即x可以提供所有t<=(x-1)/2的数字t
    //设need[t]为是否缺少数字t,have[t]为t可以提供的所有数字
    //对于所有t∈[0,m-1],满足have[t]>=need[t],f[t]=have[t]-need[t]>=0 => mex>=m <=> min(f[0...m-1])>=0
    //线段树维护f[t]值数组: 区间加->have[t]和need[t]的变化;单点更新->删除某个need[t];区间最值查询->查询f[]的区间最小值,判断当前mex是否可以再增大
    //A WONDERFUL PROBLEM!
    for(int i=0;i<=(n<<2)+10;i++) tr[i].mn=tr[i].lz=0;
    unmap<int,int>cnt;//统计每个数字出现的次数
    int ans=0;
    update1(1,0,n,0,-1);//初始have[0]=1,need[0]=1,则f[0]=-1
    for(int x:a){
        if(cnt[x]||x>ans) updateR(1,0,n,0,(x-1)/2,1);
        //如果x已经出现过或者x>当前mex,x可看作资源产出所有的t<=(x-1)/2,使have[0...t]+1,f[0...t]+1
        else{//x是需要填补的缺失资源
            update1(1,0,n,x,MX);//need[x]不需要,已经填补
            updateR(1,0,n,0,x,1);//need减少则have和f增加
        }
        cnt[x]++;
        while(query(1,0,n,0,ans)>=0){//核心推进:当f[0...ans]>=0时,当前mex可以变为ans+1
            ans++;
            updateR(1,0,n,0,ans,-1);//增加了ans这一新值(原本缺失),need[0...ans]+1,f[0...ans]-1
            if(cnt[ans]){//如果ans不是新的值,则它可以提供资源,have[0...t]+1,f[0...t]+1
                update1(1,0,n,ans,MX);//ans已经填补,need[ans]不需要
                updateR(1,0,n,0,ans,1);//need减少则have和f增加
                updateR(1,0,n,0,(ans-1)/2,-1);//同line-98,ans可提供资源
            }
        }
        cout<<ans<<" ";//输出当前[0...i]最大mex
    }
    cout<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/