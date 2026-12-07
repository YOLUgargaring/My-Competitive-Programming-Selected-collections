/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P3181 | Problem Link: https://www.luogu.com.cn/problem/P3181  */
/* Frist Meet Time:  2026-08-15 21:44:01 */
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
    bool ordBuilt;//标记是否已经构建了按len[v]从大大小排序的状态序列
    bool cntBuilt;//标记是否已经完成了查询子串出现次数所需的cnt构建
    bool dpBuilt;//标记是否已经完成了查询字典序第k小子串所需的DP构建
    const string KthSubNotfound="No such line.";//找不到第k小子串输出信息,可直接在此处修改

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
    //若有多次s的第k小子串查询推荐显式构造 SAM sam(s) 后调用此接口 sam.queryKthSub(k,type)
    string queryKthSub(int k,int type){
        string res="";
        buildDP();
        if(type==0){
            if(dp[0]<k) return KthSubNotfound;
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
                if(!found) return KthSubNotfound;
            }
        }
        else if(type==1){
            if(dpL[0]<k) return KthSubNotfound;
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
                if(!found) return KthSubNotfound;
            }
        }
        else{
            cerr<<"Query Type Error!"<<endl;
            exit(0);
        }
        return KthSubNotfound;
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

    //对外接口: 查询字符串的 本质不同第K小字典序子串(参数type=0) 或 查询位置不同第K小字典序子串(参数type=1)
    //该接口属于 SAM 类本身,可直接调用 SAM::queryKthSub(s,k,type) 进行s的字典序第k小子串查询
    //若只有单次s的查询第k小子串推荐调用此接口
    static string queryKthSub(string s,int k,int type){
        if(type!=0&&type!=1){
            cerr<<"Query Type Error!"<<endl;
            exit(0);
        }
        SAM sam(s);
        string res=sam.queryKthSub(k,type);
        return res;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s,t;
    cin>>s>>t;
    SAM sam(s);
    //设occs(x)为子串x在S中出现的次数,occt为子串x在T中出现的次数
    //则一个子串x对答案的贡献为occs(x)·occt(x),ans=∑(x∈T,x∈S){occs(x)·occt(x)}
    //一个SAM的状态v代表的子串长度区间为[len[link[v]]+1,len[v]],即状态v贡献了len[v]-len[link[v]]个子串
    //一个状态所代表的子串所出现的次数都相同,都为cnt[v],则一个状态v对答案的贡献有(len[v]-len[link[v]])×cnt[v]
    //设sum[v]为从根节点到v所有已覆盖的字符串的加权贡献,则sum[v]=len[link[v]]+(len[v]-len[link[v]])×cnt[v]
    //link[v]的长度一定小于len[v],所以处理sum[v]需按照len从小到大的状态序列处理
    //以S的SAM为匹配器扫描T,维护匹配到的状态v和当前最长公共后缀长度l
    //若当前状态v对应的T的前缀的最长匹配后缀长度为l,则所有后缀长度都在S中出现
    //若len[link[v]]<l≤len[v],则长度为[1,len[link[v]]]的贡献为sum[link[v]],状态v匹配了l-len[link[v]]个字符串,出现次数为cnt[v]
    //则当前位置对答案的贡献为sum[link[v]]+(l-len[link[v]])×cnt[v]
    sam.buildCnt();
    sam.buildOrd();
    vector<int>sum(sam.siz+1);//sum[v]:从空串到状态v的所有不同字符串在S中的出现次数加权总和
    vector<int>tord=sam.ord;
    reverse(all(tord));
    for(int v:tord){//按照len从小到大处理sum[v]
        if(v==0) continue;
        sum[v]=sum[sam.state[v].link]+(sam.state[v].len-sam.state[sam.state[v].link].len)*sam.cnt[v];
    }
    int v=0,l=0;
    int ans=0;
    for(int i=0;i<t.size();i++){
        char c=t[i];
        while(v!=0&&!sam.state[v].nxt.count(c)){
            v=sam.state[v].link;
            l=sam.state[v].len;
        }
        if(sam.state[v].nxt.find(c)==sam.state[v].nxt.end()){
            v=0;
            l=0;
            continue;
        }
        v=sam.state[v].nxt[c];
        l++;
        //答案贡献:sum[link[v]]+(l-len[link[v]])×cnt[v]
        ans+=sum[sam.state[v].link]+(l-sam.state[sam.state[v].link].len)*sam.cnt[v];
    }
    cout<<ans;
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