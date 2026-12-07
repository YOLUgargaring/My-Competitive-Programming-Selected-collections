/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
/* Problem ID: CF 1163 E | Problem Link: https://codeforces.com/problemset/problem/1163/E  */
/* Time:  2026-07-23 15:17:42 */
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

struct XOR_Basis{//线性基,用最少的数字表示异或空间
    const static int H=61;
    // const static int H=32;
    vector<int>d;//d[i]:当前线性基中最高位为i的代表元素
    vector<int>pos;//pos[i]:该基向量最晚来自哪个位置,最高位i的方向来自第几个元素
    int cnt;//线性基的秩(人话,插入到线性基中被有效保留的数的个数)

    XOR_Basis():d(H),pos(H),cnt(0){}
    XOR_Basis(int n):d(n),pos(n),cnt(0){}//有参构造,n取所有插入元素的最大值的二进制位数

    bool insert(int x){//将x插入当前线性基
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    return true;
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool insert(int x,int id){//将x插入当前线性基(带位置,用于区间异或查询的插入)
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    pos[i]=id;
                    return true;
                }
                if(pos[i]<id){
                    swap(pos[i],id);
                    swap(d[i],x);
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool canXorTo(int x){//查询给定数x是否能被当前线性基表示,即x是否可以用当前线性基中的数表示出来
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0) return false;
                x^=d[i];
            }
        }
        return true;;
    }

    void rebuild(){//重构线性基以便K-th异或查询
        for(int i=0;i<d.size();i++){
            for(int j=i-1;j>=0;j--){
                if((d[i]>>j)&1)
                    d[i]^=d[j];
            }
        }
        int id=0;
        for(int i=0;i<d.size();i++){
            if(d[i]){
                swap(d[id],d[i]);
                id++;
            }
        }
    }

    int queryMax(){//查询当前线性基所能异或出的最大值
        int res=0;
        for(int i=d.size()-1;i>=0;i--) res=max(res,res^d[i]);
        return res;
    }

    int queryMax(int L){//查询当前线性基对于原数组排除位置L之前的数所能异或出的最大值(通常用于区间异或查询)
        int res=0;
        for(int i=d.size()-1;i>=0;i--){
            if(pos[i]>=L) res=max(res,res^d[i]);
        }
        return res;
    }

    int queryCount(int x,int n){//查询当前长度为n的数组/前缀的子序列XORSUM=x的子序列个数
        if(canXorTo(x)) return 1LL<<(n-cnt);//方案数为2^(n-cnt),根据题目要求可在此处改为带模快速幂
        return 0;
    }

    int queryKth(int k,int n){//查询当前线性基能异或出的第k小的值,n:原数组大小
        bool canZero=(cnt<n);//秩小于数组大小,说明原数组存在线性相关的数,XOR第一小为0
        int all=(1LL<<cnt)-(canZero?0:1);//子序列可以异或出的结果总数
        if(k>all) return -1;
        if(canZero) k--;
        int res=0;
        for(int i=0;i<cnt;i++){
            if((k>>i)&1) res^=d[i];
        }
        return res;
    }

    void copy(vector<int>&a){//线性基复制,将另一个线性基的d[]复制进一个空线性基
        for(int &x:a) insert(x);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(int,a,n);
    int mx=ranges::max(a);
    int up=bit_width((unsigned)mx);
    //设max{a[]}=M,合法的x<=log_2(M)+1
    //一个合法的x必须满足: 0,1,2...2^x-1都能表示被S的子集异或表示
    //x合法 <=> 所有满足s<2^x的s中存在x个线性无关的数 <=> rank({s∈S|s<2^x})>=x
    //0,1,...,2^x-1的排列中任意相邻元素异或结果属于S
    //排列中任意相邻元素的二进制位只有一位不同 -> 格雷码构造
    //格雷码g(i)=i XOR i>>1 -> 序列 g(0),g(1),...,g(2^x-1) 满足任意两相邻的数二进制位恰好只有1位不同
    //设ctz(i)为数i的二进制位中末尾连续0的个数 -> 格雷码满足: g(i) XOR g(i-1)=2^ctz(i) -> 第i次移动只翻转编号为ctz(i)的一位
    //顺序找出S中所有线性无关且小于2^X的数计为step[] -> 对于最终排列ans[],其满足: ans[i] XOR ans[i-1]=step[ctz(i)]∈S
    //a XOR b=c <=> a=b XOR c -> ans[i]=ans[i-1] XOR step[ctz(i)]
    XOR_Basis xbs(up);
    vector<vector<int>>add(up+1);
    for(int v:a) add[bit_width((unsigned)v)].push_back(v);//阈值分桶,原S中的每个元素按第x轮加入
    int X=0;
    for(int x=1;x<=up;x++){//第x轮考虑S中s<2^x的,增量维护线性基
        for(int v:add[x]) xbs.insert(v);//线性基插入当前第x轮的
        if(xbs.cnt>=x) X=x;//当前线性基的秩以满足>=x,更新X
    }    
    cout<<X<<endl;
    XOR_Basis build(X);
    vector<int>ans(1<<X);
    vector<int>step;
    for(int v:a){
        if((v<(1LL<<X))&&build.insert(v)) step.push_back(v);//步长插入S中所有线性无关的数,线性基里的数可能不属于S,应该插入原S中的数
    }//插入结束后step大小刚好为X,且其中所有元素线性无关,<2^X
    for(int i=1;i<1LL<<X;i++) ans[i]=ans[i-1]^step[__builtin_ctzll(i)];
    vecoutlist(ans);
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