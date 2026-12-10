#pragma once
#include <array>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdint>
#include <stdexcept>
namespace cosmos2518 {
// Keep legacy records; the new file uses independent Viterbi segments around markers.
class Outputs {
    std::ofstream raw, descrambled, available, marker, marker_index, service, service_index;
    std::array<uint8_t,633> mask{};
    static void write(std::ofstream& f,const uint8_t* p,size_t n) {f.write(reinterpret_cast<const char*>(p),n);if(!f)throw std::runtime_error("COSMOS output write failed");}
public:
    uint64_t records=0, markers=0, services=0;
    explicit Outputs(const std::string& path):raw(path,std::ios::binary),descrambled(path+".descrambled640",std::ios::binary),available(path+".valid640",std::ios::binary),marker(path+".special384",std::ios::binary),marker_index(path+".special.csv"),service(path+".service128",std::ios::binary),service_index(path+".service.csv") {
        if(!raw||!descrambled||!available||!marker||!marker_index||!service||!service_index)throw std::runtime_error("Cannot open COSMOS output files");
        std::array<uint8_t,633*8> b{};
        for(int i=0;i<13;++i)b[i]=(0x1ade>>(12-i))&1;
        for(size_t i=13;i<b.size();++i)b[i]=b[i-9]^b[i-10]^b[i-12]^b[i-13];
        for(size_t i=0;i<b.size();++i)mask[i/8]|=b[i]<<(7-i%8);
        marker_index<<"input_symbol_index_zero_based,marker_hamming_distance\n";
        service_index<<"record_index_zero_based,pair_encoding_valid,counter_candidate,field_hex_if_valid\n";
    }
    void on_marker(uint64_t sample,const uint8_t*p,size_t n,int errors){write(marker,p,n);marker_index<<sample<<','<<errors<<'\n';marker.flush();marker_index.flush();++markers;}
    void on_record(const uint8_t* legacy,const uint8_t* candidate,const uint8_t* valid,size_t n){
        if(n!=640)throw std::runtime_error("Invalid record length");
        write(raw,legacy,n);std::array<uint8_t,640>d{},v{};
        for(size_t i=0;i<n;++i){v[i]=valid[i];d[i]=candidate[i];if(i>=3&&i<636)d[i]^=mask[i-3];d[i]&=v[i];}
        write(descrambled,d.data(),n);write(available,v.data(),n);
        if(legacy[48]==0x16&&legacy[49]==0xa8){
            bool ok=true;unsigned counter=0;std::array<uint8_t,16> f{};
            for(size_t j=0;j<128;++j){uint8_t x=d[118+j];ok&=(v[118+j]==255&&(x==0xf0||x==0x0f));unsigned bit=x>>7;f[j/8]|=bit<<(7-j%8);if(j>=96&&j<107)counter|=bit<<(j-96);}
            service_index<<records<<','<<int(ok)<<',';
            if(ok){write(service,f.data(),f.size());service_index<<counter<<','<<std::hex<<std::setfill('0');for(auto x:f)service_index<<std::setw(2)<<unsigned(x);service_index<<std::dec;++services;}else service_index<<',';
            service_index<<'\n';service.flush();service_index.flush();
        }
        ++records;
        if(records%16==0){raw.flush();descrambled.flush();available.flush();}
    }
};
}
