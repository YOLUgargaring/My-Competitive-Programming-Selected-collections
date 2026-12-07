/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: Luogu黑 | CLIST: NaN */
/* Problem ID: Luogu P4770 | Problem Link: https://www.luogu.com.cn/problem/P4770  */
/* Frist Meet Time:  2026-08-14 14:46:12 */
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
    bool ordBuilt;
    bool cntBuilt;
    bool dpBuilt;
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

struct SegTree{//线段树(单点修改,区间查询)
    struct node{
        int data=0;//维护的信息
    };
    int n;//线段树维护的区间长度
    vector<node>tree;
    SegTree(int n):n(n),tree((n+1)<<2){}

    void pushup(int root){//更新当前节点
        tree[root].data=max(tree[2*root].data,tree[2*root+1].data);
    }

    void updateP(int root,int l,int r,int p,int v){//单点修改
        if(l==r){
            tree[root].data=max(tree[root].data,v);
            return;
        }
        int md=l+(r-l)/2;
        if(p<=md) updateP(2*root,l,md,p,v);
        else updateP(2*root+1,md+1,r,p,v);
        pushup(root);
    }
    void updateP(int p,int v){updateP(1,1,n,p,v);}//对外接口

    int query(int root,int l,int r,int ql,int qr){//区间查询
        if(ql>r||qr<l) return 0;
        if(ql<=l&&r<=qr) return tree[root].data;
        int md=l+(r-l)/2;
        return max(query(2*root,l,md,ql,qr),query(2*root+1,md+1,r,ql,qr));
    }
    int query(int ql,int qr){return query(1,1,n,ql,qr);}//对外接口
};

struct Tquery{
    string t;
    int l,r,id;
};

/*
    由题意,每次询问的结果为: T的本质不同子串个数 - 同时出现在T和S[l,r]中的本质不同子串个数
    对S建立SAM_s,并记录其前缀对应的状态,即记录每次SAM_s添加字符的last为ends[p],对应前缀S[:p]的状态
    对SAM_s的后缀链接树进行DFS得到每个状态的tin[v]和tout[v]
    由p∈endpos(v) <=> ends[p]位于后缀链接树中v的子树内 -> 状态v的所有出现位置可转化为欧拉序上的区间[tin[v],tout[v]]
    将查询按r从小到大排序,线段树维护当前r之前的最靠右出现位置
    处理某个询问的r时,将所有p≤r的位置激活 -> modify(tin[ends[p]],p)
    查询状态v的子树得到max{endpos(v)∩[l,r]},即状态v在前缀S[:r]中最靠右的出现位置 -> query(tin[v],tout[v])
    若当前匹配到了T的一个长度为len的后缀,再尝试添加一个字符,则候选长度为len+1
    若它在S中某次的出现位置(结束位置)为p,则出现起点为p-(len+1)+1=p-len,若要完整位于S[l,r]内需要p-len≥l -> p≥len+l
    所以匹配过程中的一个目标状态u必须存在一个位置p∈[len+l,r] -> query(tin[u],tout[u])≥len+l判断候选串是否完整出现在S[l,r]
    以S的SAM_s为匹配器扫描T,设match[i]为T[:i]的最长合法后缀长度,match[i]为扫描到T的第i个字符后最终的len
    但match[i]统计的是每个位置的最长后缀匹配,直接累加会重复计算相同子串
    对每次查询的T建立SAM_t,按照S的插入过程记录前缀T[:p]的状态endt[p]
    设lim[u]为SAM_t的状态u所代表的子串中最长且同时出现在S[l,r]的长度,初始lim[endt[i]]=max{lim[endt[i]],match[i]}
    沿后缀链接向父节点传播信息:lim[link[u]]=max{lim[link[u]],min{lim[u],len[link[u]]}}
    最后对于每个非根状态u,累加max{0,len[u]-max{len[link[u]],lim[u]}},得出的结果即为此次查询的答案
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    int n=s.size();
    s="#"+s;
    SAM sams;
    sams.initEmpty(n);
    vector<int>ends(n+1);
    rep1(i,1,n) ends[i]=sams.extend(s[i]);
    vector<vector<int>>linkTree(sams.siz);
    rep1(v,1,sams.siz-1) linkTree[sams.state[v].link].push_back(v);
    vector<int>tin(sams.siz),tout(sams.siz);
    int timer=0;
    auto dfs=[&](int v)->void {//求后缀链接树DFS序
        vector<pair<int,int>>stk;
        stk.push_back({v,0});
        tin[v]=++timer;
        while(!stk.empty()){
            int u=stk.back().fr;
            int &idx=stk.back().sc;
            if(idx<linkTree[u].size()){
                int son=linkTree[u][idx++];
                tin[son]=++timer;
                stk.push_back({son,0});
            }
            else{
                tout[u]=timer;
                stk.pop_back();
            }
        }
    };
    dfs(0);
    int q;
    cin>>q;
    vector<Tquery>que(q);
    rep0(i,0,q){
        cin>>que[i].t>>que[i].l>>que[i].r;
        que[i].id=i;
    }
    sort(all(que),[](const Tquery &x,const Tquery &y){return x.r<y.r;});//查询按r排序
    SegTree seg(sams.siz);
    vector<int>ans(q);
    int cur=0;
    for(const auto&qs:que){
        while(cur<qs.r){
            cur++;
            seg.updateP(tin[ends[cur]],cur);
        }
        string t="#"+qs.t;
        int m=qs.t.size();
        SAM samt;
        samt.initEmpty(m);
        vector<int>endt(m+1);
        vector<int>match(m+1);//T[1..i]的最长合法后缀长度
        int v=0,len=0;
        rep1(i,1,m){//在SAM_s上扫描T,同时构建T的SAM
            char c=t[i];
            while(1){
                auto it=sams.state[v].nxt.find(c);
                if(it!=sams.state[v].nxt.end()){
                    int u=it->second;
                    //候选串长度为len+1,其位置p必须满足p∈[len+l,r],seg中维护的是p≤r时的最靠右位置,比较其是否≥len+l即可
                    if(seg.query(tin[u],tout[u])>=len+qs.l){
                        v=u;
                        len++;
                        break;
                    }
                }
                if(len==0){
                    v=0;
                    break;
                }
                len--;//当前候选失败,只缩短一个字符,只有当len缩短到link[v]的最长串长度时,才跳到link[v]
                if(v!=0&&len==sams.state[sams.state[v].link].len) v=sams.state[v].link;
            }
            match[i]=len;
            endt[i]=samt.extend(c);
        }
        vector<int>lim(samt.siz);
        rep1(i,1,m) lim[endt[i]]=max(lim[endt[i]],match[i]);
        samt.buildOrd();
        for(int u:samt.ord){//对T的SAM沿后缀链接传播每个状态能匹配到的最长长度
            int p=samt.state[u].link;
            if(p!=-1) lim[p]=max(lim[p],min(lim[u],samt.state[p].len));
        }
        //每个T的SAM状态u代表长度[len[link[u]]+1,len[u]]的所有不同子串,其中长度不超过lim[u]的部分在S[l,r]中出现,其余部分贡献到答案
        int res=0;
        rep1(u,1,samt.siz-1) res+=(samt.state[u].len-max(samt.state[samt.state[u].link].len,lim[u]));
        ans[qs.id]=res;
    }
    vecoutline(ans);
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