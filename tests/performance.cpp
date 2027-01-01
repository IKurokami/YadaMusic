// SPDX-License-Identifier: GPL-3.0-only
#include "audio/performance.h"
#include <stdexcept>
#include <iostream>
namespace fs = std::filesystem;
using namespace pm::performance;
void require(bool ok){if(!ok)throw std::runtime_error("Performance test failed");}
int main(int argc,char** argv){
    fs::path root=argc==2?fs::absolute(argv[1]):fs::temp_directory_path()/
        ("YadaCapture-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if(!fs::create_directory(root))return 3;
    auto path=root/"parts.f32";
    // Asymmetric channel values catch incorrect stem order and cursor alignment.
    {
        std::ofstream raw(path,std::ios::binary);
        for(unsigned i=0;i<48000*5;++i){
            float stereo[8]={.08f,-.04f,i%24000<350?.32f:0.f,0,.02f,.03f,.01f,.09f};
            raw.write(reinterpret_cast<const char*>(stereo),sizeof(stereo));
        }
    }
    Capture capture;
    {
    Parts parts;
    Controls c;
    c.file=path;c.fx=-1;
    {
        Tape tape(root/"master.f32");
        capture.live=&tape;
        std::array<float,960*2> block;
        for(int i=0;i<250;++i){
            block.fill(0);
            if(i==25)c.solo=0;
            if(i==50){c.solo=-1;c.gain[0]=0;}
            if(i==75){c.gain[0]=100;c.duck=1;c.echo=2;c.send=0;}
            if(i>=100&&i%25==0){++c.pulse;c.fx=i/25-3;c.slice=3;}
            parts.apply(block.data(),960,960*i,c);
            require(std::ranges::all_of(block,[](float v){return std::isfinite(v)&&std::abs(v)<1.2;}));
            if(i==0)require(std::abs(block[0]-.43f)<1e-6);
            if(i==26)require(std::abs(block[0]-.08f)<1e-6&&std::abs(block[1]+.04f)<1e-6);
            if(i==51)require(std::abs(block[0]-.03f)<1e-6);
            capture.submit(block.data(),960);
        }
        capture.detach();capture.submit(block.data(),960);
        require(!tape.failed&&tape.head.load()==240000);
    }
    }
    require(fs::file_size(root/"master.f32")==240000*8);
    {
        Tape overflow(root/"overflow.f32");
        overflow.push(nullptr,Tape::capacity+1);
        require(overflow.failed);
    }
    if(argc==1){
        for(auto name:{"master.f32","parts.f32","overflow.f32"})fs::remove(root/name);
        fs::remove(root);
    }
    std::cout<<"Capture, silence-free routing, four stereo lanes, slip FX and overflow checks passed\n";
}
