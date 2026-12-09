#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

struct Search {
    int m, n, k;
    bool strict;
    std::vector<int> a;
    std::vector<int> diffs, ord;
    std::vector<unsigned char> on;
    unsigned long long nodes = 0;
    Search(int m, int n, int k, bool strict)
        : m(m), n(n), k(k), strict(strict), diffs(m), ord(m), on(m) {
        for(int t=1;t<m;t++) ord[t] = m / std::gcd(m,t);
    }
    // Counts are folded over sign, except at t=m/2 where one pair
    // contributes two ordered differences in the same direction.
    int bucket(int d) const { return std::min(d,m-d); }
    bool extend(int x, bool keep) {
        bool ok=true;
        std::array<int,3> exceptional{};
        int used=0;
        for(int y:a) {
            int t=bucket(x-y), inc=(2*t==m?2:1);
            diffs[t]+=inc;
            if(diffs[t]<k) continue;
            if(strict || diffs[t]>k || k%ord[t]) ok=false;
            else if(std::find(exceptional.begin(),exceptional.begin()+used,t)==exceptional.begin()+used)
                exceptional[used++]=t;
        }
        if(ok && used) {
            on[x]=1;
            for(int i=0; i<used && ok; ++i) {
                const int t=exceptional[i];
                // If exactly k vertices overlap at this shift, their only
                // k-subset must be invariant. Check the orbit locally.
                auto check=[&](int y){ return !on[(y+t)%m] || on[(y+2*t)%m]; };
                for(int y:a) if(!check(y)){ok=false;break;}
                if(!check(x)) ok=false;
            }
            on[x]=0;
        }
        if(ok && keep) {on[x]=1;a.push_back(x);}
        else for(int y:a){int t=bucket(x-y);diffs[t]-=(2*t==m?2:1);}
        return ok;
    }
    void pop() {
        int x=a.back(); a.pop_back(); on[x]=0;
        for(int y:a){int t=bucket(x-y);diffs[t]-=(2*t==m?2:1);}
    }
    bool dfs(const std::vector<int>& cand, int g, int maxlast) {
        ++nodes;
        int need=n-int(a.size());
        if(need==0) return true;
        if(int(cand.size())<need) return false;
        for(size_t i=0;i+need<=cand.size();i++) {
            int x=cand[i];
            int lim=(a.size()==2)?m-(x-g):maxlast;
            if(x+(need-1)*g>lim) break;
            // cand was tested relative to a, so extend should succeed.
            if(!extend(x,true)) continue;
            if(need==1) return true;
            std::vector<int> next;
            next.reserve(cand.size()-i-1);
            const int nxtlimit=lim-(need-2)*g;
            // Do not use nxtlimit to truncate the entire candidate list:
            // later coordinates are still needed for later depths.
            for(size_t j=i+1;j<cand.size() && cand[j]<=lim;j++)
                if(cand[j]>=x+g && extend(cand[j],false)) next.push_back(cand[j]);
            if(int(next.size())>=need-1 && next.front()<=nxtlimit && dfs(next,g,lim)) return true;
            pop();
        }
        return false;
    }
    bool run() {
        if(m<n) return false;
        a.push_back(0); on[0]=1;
        for(int g=1;g*n<=m;g++) {
            if(!extend(g,true)) continue;
            std::vector<int> cand;
            for(int x=2*g;x<=m-g;x++) if(extend(x,false)) cand.push_back(x);
            if(dfs(cand,g,m-g)) return true;
            pop();
        }
        return false;
    }
};
int main(int argc,char **argv) {
    if(argc!=4 && argc!=5){std::cerr<<"usage: search K N M [strict]\n";return 2;}
    int k=std::atoi(argv[1]),n=std::atoi(argv[2]),m=std::atoi(argv[3]);
    bool strict=argc==5 && std::string(argv[4])=="strict";
    if((argc==5&&!strict)||(k!=3&&k!=4)||n<k||n>100||m<1||m>10000){std::cerr<<"invalid input\n";return 2;}
    Search s(m,n,k,strict);
    auto start=std::chrono::steady_clock::now();
    bool found=s.run();
    auto sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"{\"k\":"<<k<<",\"n\":"<<n<<",\"m\":"<<m<<",\"strict\":"<<(strict?"true":"false")
      <<",\"result\":\""<<(found?"witness":"exhausted")<<"\",\"nodes\":"<<s.nodes
      <<",\"seconds\":"<<sec<<",\"scale\":[";
    if(found) for(size_t i=0;i<s.a.size();i++) std::cout<<(i?",":"")<<s.a[i];
    std::cout<<"]}"<<std::endl;
}
