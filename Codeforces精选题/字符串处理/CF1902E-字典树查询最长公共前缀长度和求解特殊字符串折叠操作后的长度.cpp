/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
/* Problem ID: CF 1902 E | Problem Link: https://codeforces.com/problemset/problem/1902/E  */
/* Time:  2026-07-24 16:04:55 */
// #pragma GCC optimize("O3,unroll-loops")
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

class Trie {
struct Node{
    unordered_map<char,Node*>child;//存储子节点
    int pass;//记录过该节点的单词数
    int end;//记录以该节点结尾的单词数
    bool isend;//是否为叶子节点
    Node():pass(0),end(0),isend(false){}
};
private:
    Node*root;
public:
    Trie() {
        root=new Node();
    }
    
    void insert(string word) {//添加单词进字典树
        Node*node=root;
        node->pass++;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) node->child[c]=new Node();
            node=node->child[c];
            node->pass++;
        }
        node->end++;
        node->isend=true;
    }

    int countPrefix(string prefix){//查询字典树中以prefix为前缀的单词数
        Node*node=root;
        for(char c:prefix){
            if(node->child.find(c)==node->child.end()) return 0;
            node=node->child[c];
        }
        return node->pass;
    }

    int count_ST_Prefix(string word){//查询字典树中有多少单词和word有相同前缀
        Node*node=root;
        int res=0;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) return res;
            node=node->child[c];
            res+=node->end;
        }
        res+=node->pass-node->end;
        return res;
    }
    
    bool search(string word) {//查询字典树中是否存在单词word
        Node*node=searchPrefix(word);
        return node!=nullptr&&node->isend;
    }
    
    bool startsWith(string prefix) {//查询prefix是否作为字典树中某一单词的前缀
        return searchPrefix(prefix)!=nullptr;
    }
    
    Node* searchPrefix(string prefix){//查询单词前缀
        Node*node=root;
        for(char c:prefix){
            if(node->child.find(c)==node->child.end()) return nullptr;
            node=node->child[c];
        }
        return node;
    }

    int querySumLCP(string word){//查询word与字典树中所有字符串的最长公共前缀长度之和
        Node*node=root;
        int res=0;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) break;
            node=node->child[c];
            res+=node->pass;
        }
        return res;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(string,str,n);
    //每次C(a,b)折叠运算时,比较的是:a的倒数第一给字符,倒数第二个字符...;b的第一个字符,第二个字符...
    //即比较a的反转串与b的最长公共前缀
    //设s[i],s[j]的最长公共前缀长度为t[i][j]=LCP{Reverse{s[i]},s[j]}
    //则|C(s[i],s[j])|=|s[i]|+|s[j]|-2t[i][j]
    //则∑(i:1->n){∑(j:1->n){|C(s[i],s[j])|}}=2n∑(i:1->n){|s[i]|}-2∑(i:1->n){∑(j:1->n){t[i][j]}}
    //2n∑(i:1->n){|s[i]|}即所有字符串长度的2n倍
    //∑(i:1->n){∑(j:1->n){t[i][j]}}即每个字符串的反转串,所有字符串与之最长公共前缀长度之和的总和
    Trie T;
    int sumLen=0,sumLcp=0;
    range(s,str){
        sumLen+=s.size();
        T.insert(s);
    }
    range(s,str){
        reverse(all(s));
        sumLcp+=T.querySumLCP(s);//累加∑(j:1->n){LCP{Reverse{s[i]},s[j]}}
    }
    cout<<2*n*sumLen-2*sumLcp;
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