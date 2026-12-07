/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P2852 | Problem Link: https://www.luogu.com.cn/problem/P2852  */
/* Frist Meet Time:  2026-08-18 22:02:53 */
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
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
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

template<typename T> struct SuffixArray{//后缀数组
    int n;//字符串长度
    vector<T>S;//构建后缀数组的对象字符串S,1-based
    vector<int>sa;//后缀数组: sa[i]为将所有后缀排序后第i小的后缀的编号
    vector<int>rank;//后缀排名: rank[i]为第i个后缀的排名
    vector<int>rkcopy;//后缀排序辅助数组
    vector<int>height;//height[i]=LCP(sa[i],sa[i-1]): 第i名后缀与第i-1名后缀的最长公共前缀的长度(height[1]=0)
    const T apart=0;//不计入后缀数组和后缀排序的分隔符(sa[i]=rank[i]=0不影响字典序和排序)

    SuffixArray(){}

    SuffixArray(const vector<T>& s){//构建字符串s的后缀数组
        S.push_back(0);
        for(auto v:s) S.push_back(v);
        n=s.size();
        sa.assign(n+1,0);
        height.assign(n+1,0);
        rank.assign((n+1)<<1,0);
        rkcopy.assign((n+1)<<1,0);
        for(int i=1;i<=n;i++){
            if(S[i]==apart) continue;
            sa[i]=i;
            rank[i]=S[i];
        }
        build();
    }

    void build(){//后缀数组和后缀排序构建
        for(int i=1;i<n;i<<=1){
            sort(sa.begin()+1,sa.end(),[&](int x,int y){
                return rank[x]==rank[y]?rank[x+i]<rank[y+i]:rank[x]<rank[y];
            });
            rkcopy=rank;
            int p=0;
            for(int j=1;j<=n;j++){
                if(rkcopy[sa[j]]==rkcopy[sa[j-1]]&&rkcopy[sa[j]+i]==rkcopy[sa[j-1]+i]) rank[sa[j]]=p;
                else rank[sa[j]]=++p;
            }
        }
        int k=0;
        for(int i=1;i<=n;i++){
            if(rank[i]==0) continue;
            if(k) k--;
            while(S[i+k]==S[sa[rank[i]-1]+k]) k++;
            height[rank[i]]=k;
        }
    }

    int querySubNum(){//查询字符串S的本质不同子串个数
        int res=n*(n+1)/2;
        for(int i=2;i<=n;i++) res-=height[i];
        return res;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,k;
    cin>>n>>k;
    vecin(int,s,n);
    SuffixArray<int> SA(s);
    //若某个子串T在主串S出现了K次,则所有以T为前缀的后缀,在后缀数组中一定构成一个连续区间
    //由height[i]=LCP(sa[i],sa[i-1]),后缀数组中的排名区间[l,l+K-1]内的K个后缀,它们的最长公共前缀的长度为min(i:l+1->l+k-1){height[i]}
    //其中左端点位l+1的原因:height[l+1]=LCP(sa[l+1],sa[l]),已经算了sa[l],若为l则会错算sa[l-1]的
    //对每个长度为K的后缀区间做最长公共前缀查询,得到的最大值作为答案 -> ans=max(l:1->n-K+1){min(i:l+1->l+k-1){height[i]}}
    //后缀数组构建height[],单调队列/滑动窗口或线段树维护固定长度区间height[i],对于含K个后缀的区间[l,l+k-1]其滑窗范围为[l+1,l+k-1]
    //设r=l+K-1,枚举右端点r,滑窗加入height[r]后,左端点为r-K+2,滑窗范围为[r-K+2,r],单调队列维护此范围最小值
    int ans=0;
    deque<int>dq;
    for(int r=2;r<=n;r++){
        while(!dq.empty()&&SA.height[dq.back()]>=SA.height[r]) dq.pop_back();
        dq.push_back(r);
        if(r>=k){
            int l=r-k+2;
            while(!dq.empty()&&dq.front()<l) dq.pop_front();   
            ans=max(ans,SA.height[dq.front()]);
        }
    }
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