/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2700 | CLIST: NaN */
/* Problem ID: CF 2143 F | Problem Link: https://codeforces.com/problemset/problem/2143/F  */
/* Frist Meet Time:  2026-08-25 12:27:55 */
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
    // const static int H=61;
    const static int H=32;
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
                x^=d[i];
            }
        }
        return false;
    }

    void clear(){
        XOR_Basis empty((int)d.size());
        d.swap(empty.d);
        pos.swap(empty.pos);
        cnt=0;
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

    int queryKth(int k,int n){//查询当前数组构建的线性基能异或出的第k小的值,n:原数组大小,不包含空集异或结果
        bool canZero=(cnt<n);//秩小于数组大小,说明原数组存在线性相关的数,XOR第一小为0
        int all=(1LL<<cnt)-(canZero?0:1);//子序列可以异或出的结果总数
        if(k<1||k>all) return -1;
        if(canZero) k--;
        int res=0;
        for(int i=0;i<cnt;i++){
            if((k>>i)&1) res^=d[i];
        }
        return res;
    }

    int quertKthAll(int k){//不rebuild查询当前线性空间中能异或出的第k小的值,包含空集异或结果0
        if(k<1||k>(1LL<<cnt)) return -1;
        int res=0;
        int rem=cnt;
        for(int i=d.size()-1;i>=0;i--){
            if(d[i]==0) continue;
            rem--;
            int half=1LL<<rem;
            if(k<=half){
                if((res>>i)&1) res^=d[i];
            }
            else{
                k-=half;
                if(!((res>>i)&1)) res^=d[i];
            }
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

    int queryLess(int q){//查询当前线性基能异或表示的数中有多少小于q,包含空集异或结果0
        if(q<=0) return 0;
        if(q>=(1LL<<d.size())) return 1LL<<cnt;
        int rem=cnt;
        int r=0;
        int ans=0;
        for(int i=d.size()-1;i>=0;i--){
            if(d[i]) rem--;
            if((q>>i)&1){
                if(!((r>>i)&1)){
                    ans+=1LL<<rem;
                    if(d[i]==0) break;
                    r^=d[i];
                }
                else if(d[i]){
                    ans+=1LL<<rem;
                }
            }
            else if((r>>i)&1){
                if(d[i]==0) break;
                r^=d[i];
            }
        }
        return ans;
    }

    int queryLowerRank(int x){//查询线性基能表示的数排序后第一个大于等于x的位置(即x在异或空间中的排名),1-based
        return queryLess(x)+1;
    }

    void copy(vector<int>&a){//线性基复制,将另一个线性基的d[]复制进一个空线性基
        for(int &x:a) insert(x);
    }
};

const int J=21;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,q;
    cin>>n>>q;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    // 固定左端点l,设span(a[l,i])为a[l,i]的元素的异或空间,设每个元素a[i]可以修改为的元素为b[i]
    // 则为了使后面的元素容易变大但自身又不能过大,则b[i]应取span(a[l,i])中大于b[i-1]的最小值,对每个i暴力线性基查询 -> TLE!
    // 线性基只会在少数位置改变,固定l,把[l,r]分为多段[l,t1],[t1,t2]...[tn,r],每段内部可使用同一个线性基
    // 在一段[s,e]内,设区间长度为len,上一段最后选出的值为last,则需要选出大于last的最小len个可达值,若是第一段可直接从第一个可达值开始
    // 异或空间中的数和可达值包含空集异或结果0
    // 设当前线性基的值为cnt,异或空间中≤last的数为c,所有可达值的第k小为kth(),当前段最后一个值的排名rank=c+len
    // 若rank>2^cnt,则当前查询无解,有解则last更新为kth(rank)
    // 设chg[l][i]为从l开始往右扫描,第i次线性基发生改变的位置,则对于查询[l,r],第i段就从chg[l][i]开始
    // 若预处理对每个l都从左往右扫描 -> TLE! 所有考虑从右往左逆序构造chg[l],设每次构造chg[l]已经求出chg[l+1]且维护了a[l+1,n]的线性基
    // 从右往左处理时,若a[l]可以成功插入线性基,则从当前l开始,第一处变化位置为l,chg[l]={l}+chg[l+1]
    // 若a[l]已经可以被后缀[l+1,n]的线性基表示,则需要选择一组包含a[l]的新线性基,考虑如何对这种情况构建新线性基
    // 先取出当前线性基的所有原始插入位置再排序,清空当前线性基后先插入a[l],一定会插入成功
    // 再按排序后的位置重新插入原来的基向量,插入成功的位置就是新的变化位置
    // 设当前查询的段的可达值集合为V,若上一位置选了last,则当前段可选v[1]>last,v[2]>v[1]...v[len]>v[len-1]
    // 最优方案为取V中大于last的最小的len个值,若第len个值不存在则当前查询无解,因此只需要维护last,不用维护每段的所有可选值
    vector<array<int,J>>chg(n+2);
    XOR_Basis cur(J);
    irep(l,n,1){
        chg[l].fill(0);
        chg[l][0]=l;
        if(cur.insert(a[l],l)){
            rep0(j,0,J-1) chg[l][j+1]=chg[l+1][j];
        }
        else{
            vector<int>opos;//旧线性基中各基向量对应插入位置
            rep0(b,0,J){
                if(cur.d[b]) opos.push_back(cur.pos[b]);
            }
            sort(all(opos));
            cur.clear();
            cur.insert(a[l],l);
            int idx=1;
            for(int p:opos){
                if(cur.insert(a[p],p)){
                    if(idx<J) chg[l][idx++]=p;
                }
            }
        }
    }
    auto chklr=[&](int l,int r)->bool {
        XOR_Basis cur(J);
        int last=-1;
        rep0(j,0,J){
            int L=chg[l][j];
            if(L==0||L>r) break;
            int R=r;
            int nxt=(j+1<J?chg[l][j+1]:0);
            if(nxt!=0&&nxt<=r) R=nxt-1;
            int len=R-L+1;
            cur.insert(a[L]);
            int rank=(last==-1)?len:cur.queryLess(last+1)+len;
            if(rank>(1LL<<cur.cnt)) return false;
            last=cur.quertKthAll(rank);
        }
        return true;
    };
    while(q--){
        int l,r;
        cin>>l>>r;
        chklr(l,r)?cout<<"YES"<<endl:cout<<"NO"<<endl;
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