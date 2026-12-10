#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <vector>
#include <stdexcept>
#include <utility>
#include <cstddef>
namespace cosmos2518 {
inline constexpr int offsets[] = {0,12,24,29,31,60,72,78,103,115,121,135,138,139,141,151,158,170,171,186,188,194,195,197,199,205,207,219,225,227,230,231,242,247,258,273,278,284,285,292,296,299,301,303,305,312,314,316,318,320,321,328,331,334,335,343,345,348,351,353,354,357,360,362,366,372,373,377,378,381,397,399,404,410,411,414,417,418,420,425,426,427,434,438,439,442,444,446,453,461,463,465,469,475,477,480,486,488,498,503,504,507,509,524,530,531,536,537,543,549,563,564,572,575,585,594,603,606,610,622,626,632,633,634,635,689,700,706,730,732,736,748,760,761,774};
inline constexpr int signs[] = {-1,-1,1,-1,1,-1,-1,-1,1,-1,1,1,-1,1,-1,-1,-1,1,-1,-1,-1,1,1,-1,-1,1,1,-1,-1,1,-1,1,1,1,-1,1,1,-1,-1,-1,1,-1,-1,-1,-1,-1,-1,1,1,1,1,1,1,-1,-1,-1,-1,1,-1,1,1,1,1,-1,1,1,1,-1,1,1,-1,1,1,-1,-1,-1,1,-1,-1,-1,-1,-1,-1,-1,1,1,1,1,1,-1,-1,1,-1,-1,-1,1,1,-1,1,-1,1,1,1,1,1,-1,-1,-1,1,1,-1,-1,1,1,-1,-1,-1,1,1,-1,1,1,1,1,1,-1,-1,-1,-1,1,1,-1,1,1,-1};
inline constexpr uint8_t header[] = {0,72,48,214,245,31,49,94,103,191,118,106,122,87,201,212,76,211,246,166,37,200,228,130,13,181,1,56,200,28,200,124,229,98,148,210,182,72,96,237,68,77,83,66,223,227,8,110,233,87,33,147};
class Decoder {
    using Soft = int16_t;
    std::vector<Soft> rx, ordered;
    std::vector<uint8_t> bits, corrected, availability, marker_blocks;
    uint64_t rx_origin=1; // differential decision belongs to second input symbol
    size_t marker_scan=0;
    bool marker_only=false;
    int differential_polarity=1;
    bool previous_valid=false, locked=false;
    int previous=0; size_t scan=0;
    static constexpr size_t block=384, window=32*block, stride=30*block;
    std::function<void(const uint8_t*,const uint8_t*,const uint8_t*,size_t)> sink;
    std::function<void(uint64_t,const uint8_t*,size_t,int)> marker_sink;
    static int marker_distance(const Soft* p, int polarity=1) {
        static constexpr uint8_t ref[12]={0x25,0xd5,0xc0,0xce,0x89,0x90,0xf6,0xc9,0x46,0x1b,0xf7,0x9c};
        int e=0;
        for(int j=0;j<384;++j){int k=j%96;bool b=((ref[k/8]>>(7-k%8))&1)^((j/96)&1);e+=b!=(polarity*p[j]>0);if(e>8)break;}
        return e;
    }
    void set_polarity(int polarity) {
        differential_polarity=polarity;
        if(polarity<0) for(auto &v:rx) v=-v;
    }
    bool acquire_marker() {
        // Marker identifies the grid; require independent checks on surrounding blocks.
        constexpr size_t need=9*384;
        while(marker_scan+need<=rx.size()) {
            size_t k=marker_scan++;
            int polarity=1;
            if(marker_distance(rx.data()+k)>8){polarity=-1;if(marker_distance(rx.data()+k,polarity)>8)continue;}
            int good=0;
            for(int j=1;j<=8;++j)good+=syndrome(deinterleave(rx.data()+k+j*384))<=12;
            if(good>=6) { rx_origin+=k;rx.erase(rx.begin(),rx.begin()+k);set_polarity(polarity);locked=true;marker_acquired=true;return true; }
        }
        return false;
    }
    bool weighted;
    static int parity(unsigned v){return __builtin_parity(v);}
    static std::array<Soft,384> deinterleave(const Soft* p){
        std::array<Soft,384> a{};
        for(int c=0;c<6;++c) for(int n=0;n<64;++n) a[c*64+n]=p[((19*n)%64)*6+c];
        return a;
    }
    static int syndrome(const std::array<Soft,384>& a){
        int errors=0;
        for(int t=0;t<186;++t){int z=0; for(int j=0;j<7;++j){if((0171>>j)&1)z^=a[2*(t+j)]>0;if((0133>>j)&1)z^=a[2*(t+j)+1]>0;}errors+=z;}
        return errors;
    }
    bool acquire(){
        // Require a recurring sparse marker and resolve the 384-symbol phase independently.
        if(marker_only){if(acquire_marker())return true; if(marker_scan>65536){rx_origin+=marker_scan;rx.erase(rx.begin(),rx.begin()+marker_scan);marker_scan=0;}return false;}
        constexpr size_t need=3*10240+775;
        while(scan+need<=rx.size()){
            int e=0;for(size_t j=0;j<135;++j)e+=((rx[scan+offsets[j]]>0)!=(signs[j]>0));
            int polarity=1;
            if(e>=132){e=135-e;polarity=-1;}
            if(e<=3){
                int repeat=0;for(size_t j=0;j<135;++j)repeat+=((polarity*rx[scan+10240+offsets[j]]>0)!=(signs[j]>0));
                if(repeat<=3){
                    int best=100000, second=100000;size_t phase=0;
                    for(size_t p=0;p<384;p+=128){int cost=0;for(int k=0;k<40;++k)cost+=syndrome(deinterleave(rx.data()+scan+p+k*384));if(cost<best){second=best;best=cost;phase=p;}else second=std::min(second,cost);}
                    if(best<1000 && second>best+1000){rx_origin+=scan+phase;rx.erase(rx.begin(),rx.begin()+scan+phase);set_polarity(polarity);locked=true;return true;}
                }
            }
            ++scan;
        }
        if(acquire_marker())return true;
        size_t trim=std::min(scan,marker_scan);if(trim>65536){rx_origin+=trim;rx.erase(rx.begin(),rx.begin()+trim);scan-=trim;marker_scan-=trim;}
        return false;
    }
    std::vector<uint8_t> viterbi(const Soft* r,size_t n){
        int lab[64][2];for(int s=0;s<64;++s)for(int b=0;b<2;++b){int v=2*s+b;lab[s][b]=2*parity(v&0133)+parity(v&0171);}
        int a[64]={0},c[64];std::vector<uint64_t> trace(n);std::vector<uint8_t> u(n);
        for(size_t t=0;t<n;++t){int d[4];for(int k=0;k<4;++k){int e0=((k>>1)!=(r[2*t]>0)),e1=((k&1)!=(r[2*t+1]>0));d[k]=e0*(weighted?std::abs(r[2*t]):1)+e1*(weighted?std::abs(r[2*t+1]):1);}uint64_t mask=0;
            for(int s=0;s<64;++s){int p=(2*s)&63;int x=a[p]+d[lab[s][0]],y=a[p+1]+d[lab[s][1]];bool b=y<x;c[s]=b?y:x;mask|=uint64_t(b)<<s;}std::copy(c,c+64,a);trace[t]=mask;
        }
        int s=std::min_element(a,a+64)-a;
        for(size_t t=n;t-->0;){int b=(trace[t]>>s)&1;u[t]=b;s=((2*s)&63)|b;}
        return u;
    }
    int header_distance(size_t pos){
        int common=0;for(size_t j=0;j<52*8;++j){if(j>=48*8&&j<50*8)continue;common+=bits[pos+j]!=((header[j/8]>>(7-j%8))&1);if(common>4)return common;}
        int best=16;for(uint16_t v:{uint16_t(header[48]*256+header[49]),uint16_t(0x16a8),uint16_t(0x1958)}){int d=0;for(int j=0;j<16;++j)d+=bits[pos+384+j]!=((v>>(15-j))&1);best=std::min(best,d);}return common+best;
    }
    void deframe(){size_t p=0;while(p+5120<=bits.size()){
        if(header_distance(p)<=4){std::array<uint8_t,640> f{},g{},m{};for(size_t j=0;j<5120;++j){f[j/8]|=bits[p+j]<<(7-j%8);g[j/8]|=corrected[p+j]<<(7-j%8);m[j/8]|=availability[p+j]<<(7-j%8);}sink(f.data(),g.data(),m.data(),f.size());++frames;p+=5120;}else ++p;
    }if(p){bits.erase(bits.begin(),bits.begin()+p);corrected.erase(corrected.begin(),corrected.begin()+p);availability.erase(availability.begin(),availability.begin()+p);}}
    void append_window(size_t nblocks,size_t first,size_t last){
        auto legacy=viterbi(ordered.data(),nblocks*192);
        auto clean=legacy;std::vector<uint8_t> valid(legacy.size(),1);
        bool has_marker=std::any_of(marker_blocks.begin(),marker_blocks.begin()+nblocks,[](uint8_t b){return b!=0;});
        if(has_marker){size_t k=0;while(k<nblocks){
            if(marker_blocks[k]){std::fill(clean.begin()+k*192,clean.begin()+(k+1)*192,0);std::fill(valid.begin()+k*192,valid.begin()+(k+1)*192,0);++k;continue;}
            size_t start=k;while(k<nblocks&&!marker_blocks[k])++k;
            auto v=viterbi(ordered.data()+start*384,(k-start)*192);std::copy(v.begin(),v.end(),clean.begin()+start*192);
        }}
        bits.insert(bits.end(),legacy.begin()+first,legacy.begin()+last);
        corrected.insert(corrected.end(),clean.begin()+first,clean.begin()+last);
        availability.insert(availability.end(),valid.begin()+first,valid.begin()+last);
    }
    void process(bool finish){
        if(!locked&&!acquire())return;
        size_t n=rx.size()/block;for(size_t k=0;k<n;++k){const Soft* p=rx.data()+k*block;int dist=marker_distance(p);bool special=dist<=8;marker_blocks.push_back(special);
            if(special){std::array<uint8_t,48> raw{};for(size_t j=0;j<384;++j)raw[j/8]|=(p[j]>0)<<(7-j%8);if(marker_sink)marker_sink(rx_origin+k*block,raw.data(),raw.size(),dist);++markers;}
            auto a=deinterleave(p);ordered.insert(ordered.end(),a.begin(),a.end());}
        rx_origin+=n*block;rx.erase(rx.begin(),rx.begin()+n*block);
        while(ordered.size()>=window){append_window(window/block,192,window/2-192);ordered.erase(ordered.begin(),ordered.begin()+stride);marker_blocks.erase(marker_blocks.begin(),marker_blocks.begin()+stride/block);deframe();}
        if(finish&&ordered.size()>384){append_window(ordered.size()/block,192,ordered.size()/2);ordered.clear();marker_blocks.clear();deframe();}
    }
public:
    uint64_t frames=0, markers=0;
    bool marker_acquired=false;
    explicit Decoder(std::function<void(const uint8_t*,const uint8_t*,const uint8_t*,size_t)> output,bool soft=false,std::function<void(uint64_t,const uint8_t*,size_t,int)> marker_output={},bool marker_sync=false):marker_only(marker_sync),sink(std::move(output)),marker_sink(std::move(marker_output)),weighted(soft){}
    void feed(const int8_t* p,size_t n){for(size_t i=0;i<n;++i){int x=p[i];if(previous_valid){bool b=(x>0)!=(previous>0);int m=std::max(1,std::min(std::abs(x),std::abs(previous)));rx.push_back(differential_polarity*(b?m:-m));}previous=x;previous_valid=true;}process(false);}
    void finish(){process(true);}
    bool synced()const{return locked;}
    int polarity()const{return differential_polarity;}
};
}
