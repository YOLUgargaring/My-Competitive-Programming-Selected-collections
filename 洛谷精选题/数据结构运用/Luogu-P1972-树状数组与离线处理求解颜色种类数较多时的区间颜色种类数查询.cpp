// Problem ID: Luogu P1972
// Problem Link: https://www.luogu.com.cn/problem/P1972
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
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

class FwTree{
private:
    int n;
    vector<int>tree;
    int model;//取1:区间和; 取2:区间异或; 取3:区间max
    static int lowbit(int x){return x&(-x);}

public:
    FwTree(int size,int md){//根据数组长度建立一棵值全为0的树状数组
        n=size;
        model=md;
        tree.assign(n+1,0);
        if(md<1||md>3){
            cerr<<"Wrong Fenwick Tree Model Seted!"<<endl;
            cerr<<"set 1 to range sum"<<endl;
            cerr<<"set 2 to range xor"<<endl;
            cerr<<"set 3 to prefix max"<<endl;
            exit(0);
        }
    }

    FwTree(const vector<int>&a,int md){//根据1-based原数组直接建立树状数组
        model=md;
        build(a);
    }

    void build(const vector<int>&a){//使用1-based原数组重新建树
        n=a.size()-1;
        tree.assign(n+1,0);
        for(int i=1;i<=n;i++){
            int parent=i+lowbit(i);
            if(model==1){
                tree[i]+=a[i];
                if(parent<=n) tree[parent]+=tree[i];
            }
            else if(model==2){
                tree[i]^=a[i];
                if(parent<=n) tree[parent]^=tree[i];
            }
            else if(model==3){
                tree[i]=max(tree[i],a[i]);
                if(parent<=n) tree[parent]=max(tree[parent],tree[i]);
            }
            else{
                cerr<<"Wrong Fenwick Tree Model Seted!"<<endl;
                cerr<<"set 1 to range sum"<<endl;
                cerr<<"set 2 to range xor"<<endl;
                cerr<<"set 3 to prefix max"<<endl;
                exit(0);
            }
        }
    }

    void update(int p,int d){//单点更新
        for(int i=p;i<=n;i+=lowbit(i)){
            if(model==1) tree[i]+=d;
            else if(model==2) tree[i]^=d;
            else if(model==3) tree[i]=max(tree[i],d);
        }
    }

    int query(int p){//前缀查询,1-based
        int s=0;
        for(int i=p;i>0;i-=lowbit(i)){
            if(model==1) s+=tree[i];
            else if(model==2) s^=tree[i];
            else if(model==3) s=max(tree[i],s);
        }
        return s;
    }

    int query(int l,int r){//区间查询,1-based
        if(l>r) return 0;
        int res;
        if(model==3){
            cerr<<"Error, this Fenwick Tree Template only allow Prefix Max Query!"<<endl;
            exit(0);
        }
        else if(model==1) res=query(r)-query(l-1);
        else if(model==2) res=query(r)^query(l-1);
        return res;
    }

    //对外接口:求解1-based原数组a[]的逆序对数
    //该接口属于 FwTree 类本身,可直接使用 FwTree::queryInv(a) 调用进行逆序对数查询
    static int queryInv(const vector<int>&a){
        vector<int>v(a.begin()+1,a.end());
        ranges::sort(v);
        v.erase(unique(v.begin(),v.end()),v.end());//离散化
        FwTree T(v.size(),1);
        int m=a.size()-1;
        int res=0;
        for(int i=1;i<=m;i++){
            int id=lower_bound(v.begin(),v.end(),a[i])-v.begin()+1;
            res+=i-1-T.query(id);//已插入i-1个数,减去小于等于a[i]的个数,剩下的均能组成逆序对
            T.update(id,1);
        }
        return res;
    }
};

void ktn(){
    // 对于一次查询[l,r],若某颜色不在[l,r]出现过,则其在前缀[:r]的最后一次出现位置一定小于r,反正一定不小于r
    // 若按照查询的右端点从小到大排序离线处理,则只需维护前缀[:r]中每种颜色的最后一次出现位置,考虑运用值域树状数组
    // 排序查询后扫描数组,若当前位置i的颜色a[i]之前出现过则将其上次出现位置对应树状数组值-1
    // 然后将当前位置i对应的树状数组值+1,[l,r]区间和即为[l,r]不同颜色种数
    int n,q;
    cin>>n;
    vector<int>a(n+1);
    int N=0;
    rep(i,1,n){
        cin>>a[i];
        N=max(a[i],N);
    }
    cin>>q;
    vector<array<int,3>>qry(q+1);
    vector<int>ans(q+1);
    rep(i,1,q){
        qry[i][0]=i;
        cin>>qry[i][1]>>qry[i][2];
    }
    sort(qry.begin()+1,qry.end(),[](array<int,3>&a,array<int,3>&b){
        return a[2]<b[2];
    });
    FwTree T(n,1);
    vector<int>last(N+1);
    int now=1;
    for(auto [id,l,r]:qry){
        // cerr<<id<<" "<<l<<" "<<r<<endl;
        if(id==0) continue;
        while(now<=r){
            if(last[a[now]]) T.update(last[a[now]],-1);
            T.update(now,1);
            last[a[now]]=now;
            now++;
        }
        ans[id]=T.query(l,r);
    }
    rep(i,1,q) cout<<ans[i]<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}