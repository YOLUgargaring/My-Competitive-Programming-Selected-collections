/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2200 | CLIST: NaN */
/* Problem ID: CF 427 D | Problem Link: https://codeforces.com/problemset/problem/427/D  */
/* Frist Meet Time:  2026-08-13 22:41:28 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
// #define int long long int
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
    vector<int>ord;//状态序列,通常按len[v]降序排列
    vector<int>dp;//查询本质不同第K小子串所用DP
    vector<int>dpL;//查询位置不同第K小子串所用DP
    int maxn;//最大状态数
    int siz;//当前状态数
    int last;//上一个处理的状态
    int differentSub;//当前字符串的本质不同子串个数
    bool ordBuilt;
    bool cntBuilt;
    bool dpBuilt;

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
        ordBuilt=false;
        cntBuilt=false;
        dpBuilt=false;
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

    void buildOrd(){//构造按len降序排列的状态序列
        if(ordBuilt) return;
        ord.assign(siz,0);
        iota(ord.begin(),ord.end(),0);
        sort(ord.begin(),ord.end(),[&](int x,int y){return state[x].len<state[y].len;});
        reverse(ord.begin(),ord.end());
        ordBuilt=true;
    }

    //字符串末尾新增字符后状态更新,再次调用buildOrd,buildCnt,buildDP需要重置ord,cnt,dp
    void ordReset(){
        ordBuilt=false;
        cntBuilt=false;
        dpBuilt=false;
    }

    void buildCnt(){//统计每个状态子串出现次数
        if(cntBuilt) return;
        buildOrd();
        for(int v:ord){
            if(state[v].link!=-1) cnt[state[v].link]+=cnt[v];
        }
        cntBuilt=true;
    }

    void buildDP(){
        if(dpBuilt) return;
        buildOrd();
        dp.assign(siz+1,0);
        dpL.assign(siz+1,0);
        buildCnt();
        for(int v:ord){
            dp[v]=(v==0)?0:1;
            dpL[v]=(v==0)?0:cnt[v];
            for(const auto&[c,u]:state[v].nxt) dp[v]+=dp[u];
            for(const auto&[c,u]:state[v].nxt) dpL[v]+=dpL[u];
        }
        dpBuilt=true;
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

    //查询字符串的第K小子串: type=0 查询本质不同第K小;type=1 查询位置不同第K小
    string queryKthSub(int k,int type){
        string res="";
        buildDP();
        if(type==0){
            if(dp[0]<k) return "-1";
            int v=0;
            while(1){
                int wv=(v==0)?0:1;
                if(k<=wv) return res;
                k-=wv;
                bool found=false;
                for(const auto&[c,u]:state[v].nxt){
                    if(k>dp[u]) k-=dp[u];
                    else{
                        res+=c;
                        v=u;
                        found=true;
                        break;
                    }
                }
                if(!found) return "-1";
            }
        }
        else if(type==1){
            if(dpL[0]<k) return "-1";
            int v=0;
            while(1){
                int wv=(v==0)?0:cnt[v];
                if(k<=wv) return res;
                k-=wv;
                bool found=false;
                for(const auto&[c,u]:state[v].nxt){
                    if(k>dpL[u]) k-=dpL[u];
                    else{
                        res+=c;
                        v=u;
                        found=true;
                        break;
                    }
                }
                if(!found) return "-1";
            }
        }
        else{
            cerr<<"Query Type Error!"<<endl;
            exit(0);
        }
        return "-1";
    }

    //对外接口: 查询两个字符串的最长公共子串LCS
    //该接口属于 SAM 类本身,可直接调用 SAM::queryLCS(s,t) 进行LCS查询
    static pair<string,int> queryLCS(const string &s,const string &t){
        SAM sam(s);
        int lenLCS=0;
        int endpos=0;
        int v=0,l=0;
        for(int i=0;i<t.size();i++){
            char c=t[i];
            while(v!=-1&&!sam.state[v].nxt.count(c)){
                v=sam.state[v].link;
                l=sam.state[v].len;
            }
            if(v==-1){
                v=0;
                l=0;
                continue;
            }
            v=sam.state[v].nxt[c];
            l++;
            if(l>lenLCS){
                lenLCS=l;
                endpos=i;
            }
        }
        string LCS=t.substr(endpos-lenLCS+1,lenLCS);
        return {LCS,lenLCS};
    }

    //对外接口: 查询多个字符串的共同最长公共子串LCS
    //该接口属于 SAM 类本身,可直接调用 SAM::queryMultiLCS(str) 进行多串LCS查询
    static int queryMultiLCS(const vector<string>&str){
        string base;
        int minlen=INT_MAX/2;
        int idx;
        for(int i=0;i<str.size();i++){
            if(str[i].size()<minlen){
                base=str[i];
                minlen=str[i].size();
                idx=i;
            }
        }
        SAM sam(base);
        sam.buildOrd();
        vector<int>best(sam.siz+1);
        vector<int>LCSlen(sam.siz+1);
        for(int v=1;v<=sam.siz;v++) LCSlen[v]=sam.state[v].len;
        for(int i=0;i<str.size();i++){
            if(i==idx) continue;
            fill(best.begin(),best.end(),0);
            string t=str[i];
            int v=0,l=0;
            for(int i=0;i<t.size();i++){
                char c=t[i];
                while(v!=-1&&!sam.state[v].nxt.count(c)){
                    v=sam.state[v].link;
                    if(v!=-1) l=sam.state[v].len;
                }
                if(v==-1){
                    v=0;
                    l=0;
                    continue;
                }
                v=sam.state[v].nxt[c];
                l++;
                best[v]=max(best[v],l);
            }
            for(int v:sam.ord){
                int p=sam.state[v].link;
                if(p!=-1) best[p]=max(best[p],min(best[v],sam.state[p].len));
            }
            for(int v=1;v<=sam.siz;v++) LCSlen[v]=min(LCSlen[v],best[v]);
        }
        int res=*max_element(LCSlen.begin(),LCSlen.end());
        return res;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s,t;
    cin>>s>>t;
    int n=s.size();
    int m=t.size();
    //SAM中的一个状态v对应一个子串长度区间,若cnt[v]=1,则v所代表的子串都只出现1次
    //仿照求LCS的逻辑,构建s的SAM_s,扫描t,维护当前匹配状态v和以当前位置结尾且出现在s中的最长匹配长度
    //扫描到t[i]得到的最终状态v,当cnt_s[v]=1时,SAM_s所给出的合法长度区间[L1,R1]为: [ len_s[link[v]]+1,l ]
    //处理完s的子串唯一性后需要处理t的,对t也构建SAM_t
    //设pos_t[i]为SAM_t插入t[i]后的last,即为前缀t[:i]对应的终止状态 -> pos_t[i]代表SAM_t中的一个状态
    //若cnt_t[pos_t[i]],则此状态对应的所有后缀长度[len_t[link[pos_t[i]]]+1,len_t[pos_t[i]]]在t中只出现过一次
    //所以SAM_t所给出的合法长度区间[L2,R2]为: [ len_t[link[pos_t[i]]]+1,len_t[pos_t[i]] ]
    //当前位置i的候选长度必须同时满足:在s中存在且唯一,在t中存在且唯一 -> 取两个SAM所给出的合法区间的交集
    //即需要取L=max{L1,L2},R=min{R1,R2},当L<=R时说明存在合法公共子串,当前最短公共子串长度即为L
    SAM sams(s);
    sams.buildCnt();
    SAM samt;
    vector<int>post(m);//插入t[i]后的last状态,即前缀t[:i]对应的终止状态
    samt.initEmpty(m);
    for(int i=0;i<m;i++) post[i]=samt.extend(t[i]);
    samt.buildCnt();
    int ans=MX;
    int v=0,l=0;
    for(int i=0;i<m;i++){
        char c=t[i];
        while(v!=-1&&!sams.state[v].nxt.count(c)){
            v=sams.state[v].link;
            if(v!=-1) l=sams.state[v].len;
        }
        if(v==-1){
            v=0;
            l=0;
            continue;
        }
        v=sams.state[v].nxt[c];
        l++;
        int p=post[i];
        if(sams.cnt[v]!=1||samt.cnt[p]!=1) continue;
        int L1=sams.state[sams.state[v].link].len+1;
        int R1=l;
        int L2=samt.state[samt.state[p].link].len+1;
        int R2=samt.state[p].len;
        int L=max(L1,L2);
        int R=min(R1,R2);
        if(L<=R) ans=min(ans,L);  
    }
    ans==MX?cout<<-1:cout<<ans;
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