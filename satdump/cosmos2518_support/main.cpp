#include "core.hpp"
#include "outputs.hpp"
#include "core/plugin.h"
#include "core/module.h"
#include "logger.h"
#include <atomic>
#include <fstream>
#include <memory>
#include <chrono>
#include <thread>

class Cosmos2518Module : public ProcessingModule {
    std::atomic<uint64_t> count{0}, markers{0}, services{0}, input_symbols{0};
    std::atomic<int> input_status{0}; // 0 opening, 1 receiving, 2 stopped, 3 error
    std::atomic<int> last_read{0}, differential_polarity{0};
    std::atomic<bool> locked{false};
public:
    using ProcessingModule::ProcessingModule;
    std::vector<ModuleDataType> getInputTypes() override {return {DATA_FILE,DATA_STREAM};}
    std::vector<ModuleDataType> getOutputTypes() override {return {DATA_FILE};}
    void process() override {
        const std::string output_path=d_output_file_hint+".frames640";
        input_symbols=0;input_status=0;last_read=0;differential_polarity=0;count=0;markers=0;services=0;locked=false;
        std::unique_ptr<cosmos2518::Outputs> outputs;
        try {outputs=std::make_unique<cosmos2518::Outputs>(output_path);}
        catch(const std::exception &e){input_status=3;logger->error("COSMOS 2518: %s",e.what());return;}
        for(const char* suffix:{"",".descrambled640",".valid640",".special384",".special.csv",".service128",".service.csv"})d_output_files.push_back(output_path+suffix);
        std::ofstream soft_capture(output_path+".input.soft",std::ios::binary);
        if(!soft_capture){input_status=3;logger->error("COSMOS 2518: cannot open diagnostic soft capture");return;}
        d_output_files.push_back(output_path+".input.soft");
        cosmos2518::Decoder decoder([&](const uint8_t*p,const uint8_t*c,const uint8_t*v,size_t n){outputs->on_record(p,c,v,n);count=outputs->records;services=outputs->services;},d_parameters.value("soft_metrics",false),[&](uint64_t i,const uint8_t*p,size_t n,int e){outputs->on_marker(i,p,n,e);markers=outputs->markers;},d_parameters.value("marker_sync",false));
        try {
        auto ingest=[&](const int8_t* p,size_t n){
            soft_capture.write(reinterpret_cast<const char*>(p),n);
            soft_capture.flush();
            if(!soft_capture)throw std::runtime_error("Diagnostic soft capture write failed");
            input_symbols.fetch_add(n);input_status=1;
            decoder.feed(p,n);locked=decoder.synced();if(decoder.synced())differential_polarity=decoder.polarity();
        };
        std::array<int8_t,8192> buf{};
        if(input_data_type==DATA_FILE){
            std::ifstream in(d_input_file,std::ios::binary);
            if(!in){input_status=3;logger->error("COSMOS 2518: cannot open input");return;}
            while(in.read(reinterpret_cast<char*>(buf.data()),buf.size())||in.gcount()) {ingest(buf.data(),in.gcount());}
        } else {
            while(input_active.load()) {
                const int available=input_fifo->getReadable();
                if(available<=0) {std::this_thread::sleep_for(std::chrono::milliseconds(5));continue;}
                const int n=input_fifo->read(reinterpret_cast<uint8_t*>(buf.data()),std::min<int>(available,buf.size()));
                last_read=n;
                if(n<=0){if(!input_active.load())break;std::this_thread::sleep_for(std::chrono::milliseconds(5));continue;}
                ingest(buf.data(),n);
            }
        }
        decoder.finish();locked=decoder.synced();if(decoder.synced())differential_polarity=decoder.polarity();input_status=2;
        } catch(const std::exception &e){input_status=3;logger->error("COSMOS 2518: %s",e.what());}
        outputs.reset();
        module_stats["acquired"]=locked.load();
        module_stats["differential_polarity"]=differential_polarity.load();
        module_stats["input_symbols"]=input_symbols.load();
        module_stats["frames"]=count.load();
        module_stats["markers"]=markers.load();
        module_stats["service_fields"]=services.load();
        logger->info("COSMOS 2518: %llu frames written",static_cast<unsigned long long>(count.load()));
    }
    void drawUI(bool window) override {ImGui::Begin("COSMOS 2518 decoder",nullptr,window?0:NOWINDOW_FLAGS);ImGui::Text("Acquisition: %s",locked.load()?"LOCKED":"SEARCHING");ImGui::Text("Differential polarity: %s",differential_polarity.load()==0?"UNKNOWN":differential_polarity.load()<0?"INVERTED":"NORMAL");ImGui::Text("Input: %s",input_status.load()==0?"WAITING":input_status.load()==1?"RECEIVING":input_status.load()==2?"STOPPED":"ERROR");ImGui::Text("Input symbols: %llu",static_cast<unsigned long long>(input_symbols.load()));ImGui::Text("Last FIFO read: %d",last_read.load());ImGui::Text("640-byte records: %llu",static_cast<unsigned long long>(count.load()));ImGui::Text("384-symbol markers: %llu",static_cast<unsigned long long>(markers.load()));ImGui::Text("Valid 128-bit fields: %llu",static_cast<unsigned long long>(services.load()));ImGui::End();}
    static std::string getID(){return "cosmos2518_decoder";}
    std::string getIDM() override{return getID();}
    static std::vector<std::string> getParameters(){return {"soft_metrics","marker_sync"};}
    static std::shared_ptr<ProcessingModule> getInstance(std::string i,std::string o,nlohmann::json p){return std::make_shared<Cosmos2518Module>(i,o,p);}
};
class Cosmos2518Support : public satdump::Plugin {
public:
    std::string getID(){return "cosmos2518_support";}
    void init(){satdump::eventBus->register_handler<RegisterModulesEvent>(registerModules);}
    static void registerModules(const RegisterModulesEvent &evt){REGISTER_MODULE_EXTERNAL(evt.modules_registry,Cosmos2518Module);}
};
PLUGIN_LOADER(Cosmos2518Support)
