/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2300 | CLIST: NaN */
/* Problem ID: CF 845 G | Problem Link: https://codeforces.com/problemset/problem/845/G  */
/* Time:  2026-07-25 22:06:39 */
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

/*
    求解1->n的路径边权XORSUM的最值,先随便找出一条1->n的路径P,将其路径边权XORSUM为一个基础解X
    对于另一条1->n的路径P',设其路径边权XORSUM为X',P和P'重叠在一起,一定会形成若干环,对于重叠的边,边权异或为0
    所以X XOR X'的值一定为原图中若干环上的边权XORSUM的异或和,即X=X' XOR CycleX,CycleX来自图上的环的边权XORSUM
    从起点1开始DFS图,生成一棵DFS树,设dis[u]:根节点1到点u的路径边权XORSUM
    形成生成树后,对于原图边集E,对所有(u,v,w)做dis[u] XOR dis[v] XOR w即可得到所有环的边权XORSUM
    将这些边权XORSUM插入线性基,得到所有环边权XORSUM的异或空间
    对一开始的基础路径,形象化来看,将一个环和该路径重合,重叠的边抛去,未重合的边作为新的路径边,选择若干个环就得到了若干种不同路径
    所以最终答案即为X与所有环边权XORSUM组成的环边权异或子集的异或结果最值
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vector<array<int,3>>eg;
    vector<vector<pii>>tu(n+1);
    rep0(i,0,m){
        int u,v,w;
        cin>>u>>v>>w;
        eg.push_back({u,v,w});
        tu[u].push_back({v,w});
        tu[v].push_back({u,w});
    }
    vector<bool>vis(n+1);
    vector<int>dis(n+1);//dis[u]:按DFS序生成的DFS生成树中点1到点u的路径边权XORSUM
    auto dfs=[&](auto&self,int u)->void {//DFS图生成DFS树的路径边权XORSUM
        vis[u]=true;
        for(auto &[v,w]:tu[u]){
            if(vis[v]) continue;
            dis[v]=dis[u]^w;
            self(self,v);
        }
    };
    dfs(dfs,1);
    XOR_Basis xbs;
    for(auto &[u,v,w]:eg) xbs.insert(dis[u]^dis[v]^w);//将图上所有环的边权异或和插入线性基
    cout<<xbs.queryMinWith(dis[n]);//dis[n]与图上环边权异或和组成的异或空间的异或结果最值即为答案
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