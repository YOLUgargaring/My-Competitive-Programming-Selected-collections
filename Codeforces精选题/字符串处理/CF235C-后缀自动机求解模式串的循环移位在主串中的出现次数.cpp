/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2700 | CLIST: NaN */
/* Problem ID: CF 235 C | Problem Link: https://codeforces.com/problemset/problem/235/C  */
/* Frist Meet Time:  2026-08-12 21:07:52 */
#pragma GCC optimize("O3,unroll-loops")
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
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

struct SAM{//后缀自动机
    struct node{//状态节点
        int len;//该状态对应的最长字串长度
        int link;//该状态的后缀链接
        map<char,int>nxt;//转移列表
    };
    vector<node>state;//状态节点池
    vector<int>cnt;//当前状态里所有子串的出现次数(一个状态的子串出现次数都相同)
    int maxn;//最大状态数
    int siz;//当前状态数
    int last;//上一个处理的状态
    int differentSub;//当前字符串的本质不同子串个数

    SAM(){}

    SAM(string s){//构造字符串s的SAM
        int n=s.size();
        initEmpty(n);
        for(const auto&c:s) extend(c);
    }

    void initEmpty(int n){//构造只有初始节点的空SAM
        maxn=2*n+1;
        state.assign(maxn,{});
        cnt.assign(maxn,0);
        state[0].len=0;
        state[0].link=-1;
        siz=1;
        last=0;
        differentSub=0;
    }

    int extend(char c){//在字符串末尾新增一个字符更新SAM,并返回当前的最后一个状态
        int cur=siz++;
        state[cur].len=state[last].len+1;
        int p=last;
        while(p!=-1&&!state[p].nxt.count(c)){
            state[p].nxt[c]=cur;
            p=state[p].link;
        }
        if(p==-1) state[cur].link=0;
        else{
            int q=state[p].nxt[c];
            if(state[p].len+1==state[q].len) state[cur].link=q;
            else{
                int clone=siz++;
                state[clone].len=state[p].len+1;
                state[clone].nxt=state[q].nxt;
                state[clone].link=state[q].link;
                while(p!=-1&&state[p].nxt[c]==q){
                    state[p].nxt[c]=clone;
                    p=state[p].link;
                }
                state[q].link=state[cur].link=clone;
            }
        }
        last=cur;
        cnt[last]++;
        //SAM中的一个状态v对本质不同子串个数的贡献为len[v]-len[link[v]]
        differentSub+=state[last].len-state[state[last].link].len;
        return cur;
    }

    void buildCnt(){//统计每个状态子串出现次数
        vector<int>ord(siz);
        iota(ord.begin(),ord.end(),0);
        sort(ord.begin(),ord.end(),[&](int x,int y){return state[x].len<state[y].len;});
        ranges::reverse(ord);
        for(int v:ord){
            if(state[v].link!=-1) cnt[state[v].link]+=cnt[v];
        }
    }

    int querySubNum(){//查询当前本质不同子串的个数
        return differentSub;
    }

    int queryOCC(string t){//查询模式串t在主串s中的出现次数
        int v=0;
        for(char c:t){
            if(!state[v].nxt.count(c))
                return 0;
            v=state[v].nxt[c];
        }
        return cnt[v];
    }
};

/*
    SAM的一个状态代表一个endpos等价类,状态v对应子串出现次数cnt[v]=|endpos(v)|,即状态v所代表的任意一个字符串在主串中都出现了cnt[v]次
    对于一个模式串T,若其在SAM上对应的状态为v,则模式串T在主串S中的出现次数OCC(T)=cnt[v]
    对于T的所有循环移位,其都在T+T这一个拼接字符串T'中,所以T+T中长度为|T|的子串即为T的循环移位
    若对每个循环移位都在SAM上queryOCC,则时间复杂度为O(|T|^2) -> TLE!
    所以不能构造每个循环移位,考虑连续扫描T',每次查询只需扫描2|T|-1个字符
    SAM可以在线维护当前模式串的最长后缀是否为S的子串 -> 设v为当前匹配后缀在SAM中的状态,l为此后缀的实际匹配长度
    若当前扫描到了T'的某个位置,维护l使得当前扫描前缀的最长后缀长度为l且是S的子串,v即为该长度为l的后缀在SAM中的对应状态
    若当前字符能继续走就继续走,和SAM的extend的情况1类似,即当前匹配后缀可以成功向右延长一个字符
    若当前匹配长度为l但state[v].nxt[c]不存在则发生了失配,需要跳link -> v=link[v],l=len[link[v]]
    如果最终v=-1,则无法找到匹配后缀,即T'中根本不存在能和S匹配的子串,答案为0
    设|T|=m,如果最终l<m,则没有形成一个完整的循环移位,也不符合匹配,当l>=m时才说明扫描结束位置的长度为m的子串已经在S中出现
    对于l>m的需要将状态调整到len[link[v]]<m≤len[v]的状态,即从最长匹配后缀重新定位至长度恰好为m的当前窗口所在的endpos等价类
    重新定位后cnt[v]才对应当前这个长度为m的循环移位在S中出现的位置集合,cnt[v]即出现次数,当前查询答案加上cnt[v]
    因为某些模式串的延拓拼接T'中可能有重复的窗口,如T=aaaa,T'=T+T=aaaaaaaa,长度为4的窗口都是"aaaa",重复出现
    所以需要多一个vis数组来判断当前这个SAM状态是否已经为当前查询贡献了答案
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    SAM sam(s);
    sam.buildCnt();
    int q;
    cin>>q;
    vector<int>vis(sam.siz+1);
    rep1(i,1,q){
        string t;
        cin>>t;
        int m=t.size();
        int v=0;//当前匹配后缀在SAM中的状态
        int l=0;//当前后缀的实际匹配长度
        int ans=0;
        rep0(j,0,2*m-1){
            char c=t[j%m];
            while(v!=-1&&!sam.state[v].nxt.count(c)){//失配跳link
                v=sam.state[v].link;//对应v=link[v]
                l=sam.state[v].len;//对应len[link[v]]作为新的最长后缀长度
            }
            if(v==-1){
                v=0;
                l=0;
                continue;
            }
            v=sam.state[v].nxt[c];
            l++;
            if(l>=m){
                while(sam.state[sam.state[v].link].len>=m) v=sam.state[v].link;//调整状态v到len[link[v]]<m
                l=m;
                if(vis[v]!=i){//贡献过的不重复统计
                    vis[v]=i;
                    ans+=sam.cnt[v];
                }
            }
        }
        cout<<ans<<endl;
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