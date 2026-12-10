#include "cosmos2518_support/core.hpp"
#include "cosmos2518_support/outputs.hpp"
#include <fstream>
#include <iostream>
#include <string>
int main(int argc,char**argv){if(argc<3){std::cerr<<"Usage: cosmos2518_test input.soft output.frames640 [--soft] [--marker-sync]\n";return 2;}bool soft=false,marker=false;for(int i=3;i<argc;++i){std::string a=argv[i];if(a=="--soft")soft=true;else if(a=="--marker-sync")marker=true;else return 2;}
try{std::ifstream in(argv[1],std::ios::binary);if(!in)return 2;cosmos2518::Outputs out(argv[2]);cosmos2518::Decoder decoder([&](auto p,auto c,auto v,size_t n){out.on_record(p,c,v,n);},soft,[&](auto i,auto p,size_t n,int e){out.on_marker(i,p,n,e);},marker);std::array<int8_t,8192>b;while(in.read(reinterpret_cast<char*>(b.data()),b.size())||in.gcount())decoder.feed(b.data(),in.gcount());decoder.finish();std::cout<<"Records: "<<out.records<<"; markers: "<<out.markers<<"; valid service fields: "<<out.services<<"; marker acquisition: "<<decoder.marker_acquired<<"; differential polarity: "<<decoder.polarity()<<"\n";return out.records?0:1;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 2;}}
