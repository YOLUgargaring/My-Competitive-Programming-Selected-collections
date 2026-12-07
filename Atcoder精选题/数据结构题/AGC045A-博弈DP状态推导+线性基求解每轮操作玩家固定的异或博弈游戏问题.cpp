/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: 2070 */
/* Problem ID: AT AGC045 A | Problem Link: https://atcoder.jp/contests/agc045/tasks/agc045_a  */
/* Frist Meet Time:  2026-08-22 14:17:58 */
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
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 1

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

    int queryMaxWith(int x){//查询x与线性基可表示值异或后的最大值
        int res=x;
        for(int i=d.size()-1;i>=0;i--){
            res=max(res,res^d[i]);
        }
        return res;
    }

    int queryMinWith(int x){//查询x与线性基可表示值异或后的最小值
        int res=x;
        for(int i=d.size()-1;i>=0;i--){
            res=min(res,res^d[i]);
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
    string s;
    cin>>s;
    //若s[n]=1,1号必胜,因为若第n-1轮后的x>0,1号什么都不做,x≠0,1号获胜;若第n-1轮后的x=0,1号使x=x XOR a[n],x≠0,1号获胜
    //若s[n]=0,需满足第n-1轮后的x=0或x=a[n]时0号才必胜
    //往前推导s[n-1]处的状态,设第n-2轮后的x为x',只考虑s[n]=0的情况
    //若s[n-1]=0,满足x'=0 ∨ x'=a[n] ∨ x'=a[n-1] XOR a[n] ∨ x'=a[n-1]时0号必胜
    //若s[n-1]=1,满足x'≠0 ∨ x'≠a[n] ∨ x'≠a[n-1] XOR a[n] ∨ x'≠a[n-1]时0号必胜
    //考虑维护0号玩家的必胜状态,设S[i]为i-1轮后0号玩家必胜的x取值的集合
    //S[n]={0,a[n]},s[n]=0;{},s[n]=1 -> S[i]={x|x∈S[i+1]∨(x XOR a[i])∈S[i+1]},s[i]=0;{x|x∈S[i+1]∧(x XOR a[i])∈S[i+1]},s[i]=1  
    //对于s[i]=0的情况,S[i]即为a[i,n]的子序列的异或结果集合 -> 从a[n]开始倒序建立线性基,s[i]=0时,线性基插入a[i]
    //对于s[i]=1的情况,若a[i]∈S[i+1],则对于任意的x∈S[i+1],(x XOR a[i])∈S[i+1],此时0号必胜
    //                若a[i]不属于S[i+1],则不存在着x∈S[i+1]使得(x XOR a[i])∈S[i+1],此时S[i]为空集,0号直接必败
    //所以倒序遍历s[],对于s[i]=0的情况插入a[i]至线性基,对于s[i]=1的情况若a[i]不能被线性基表示则直接返回1号必胜
    if(s[n-1]=='1') quit(1);
    XOR_Basis xbs;
    irep(i,n-1,0){
        if(s[i]=='0') xbs.insert(a[i]);
        else if(!xbs.canXorTo(a[i])) quit(1);
    }
    cout<<0<<endl;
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
  
