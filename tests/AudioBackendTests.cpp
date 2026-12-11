#include "engine/AudioBackend.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace citylab;
void require(bool ok,const char* why) { if(!ok) throw std::runtime_error(why); }
void word(std::ofstream& f,unsigned n,int bytes) { for(int i=0;i<bytes;++i)f.put(char((n>>(8*i))&255)); }
void tone(const std::filesystem::path& path) {
    std::ofstream f(path,std::ios::binary);
    const unsigned samples=48000;
    f.write("RIFF",4);word(f,36+samples*2,4);f.write("WAVEfmt ",8);word(f,16,4);
    word(f,1,2);word(f,1,2);word(f,48000,4);word(f,96000,4);word(f,2,2);word(f,16,2);
    f.write("data",4);word(f,samples*2,4);
    for(unsigned i=0;i<samples;++i)word(f,static_cast<unsigned>(static_cast<int>(12000*std::sin(i*440*6.28318530718/48000))),2);
}
struct Fixture {
    std::filesystem::path folder=std::filesystem::temp_directory_path()/
        ("citylab-audio-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Fixture() { std::filesystem::create_directories(folder);tone(folder/"one.wav");tone(folder/"two.wav");std::ofstream(folder/"invalid.mp3")<<"not audio"; }
    ~Fixture() { std::error_code ec;std::filesystem::remove_all(folder,ec); }
};
double energy(const std::vector<float>& data,int channel) { double e=0;for(size_t i=channel;i<data.size();i+=2)e+=data[i]*data[i];return e; }
int main(int argc,char** argv) {
    if (argc>1) {
        auto device=std::make_shared<AudioDevice>(true);
        require(device->ready,"offline decoder initialization");
        for(int i=1;i<argc;++i) {
            AudioPlaylistOptions options;options.source={0,0,0};options.fadeSeconds=.01f;
            auto music=makeSpatialPlaylistOnDevice({argv[i]},options,80,100,device);
            require(music->available(),"recording failed to load");
            Frame frame;frame.dt=.1f;music->update(frame);
            auto pcm=device->render(96000);
            double e=energy(pcm,0)+energy(pcm,1);
            require(e>.00001,"recording produced silence in its first two seconds");
            std::cout<<music->currentTrack()<<": decoded nonzero stereo PCM, RMS="<<std::sqrt(e/pcm.size())<<'\n';
        }
        return 0;
    }
    Fixture files;auto device=std::make_shared<AudioDevice>(true);
    require(device->ready,"offline audio engine initialization");
    AudioPlaylistOptions options;options.source={10,0,0};options.fadeSeconds=.01f;
    auto music=makeSpatialPlaylistOnDevice({files.folder/"missing.mp3",files.folder/"invalid.mp3",files.folder/"one.wav",files.folder/"two.wav"},options,80,100,device);
    require(music->available(),"valid WAVs must load despite missing/corrupt files");
    require(music->currentTrack()=="one.wav","missing recordings skipped in order");
    Frame frame;frame.dt=.1f;music->update(frame);
    auto right=device->render(4096);
    require(energy(right,1)>.01 && energy(right,1)>energy(right,0)*5,"right-panned decoded PCM");
    frame.cameraForward={0,0,1};music->update(frame);
    auto left=device->render(4096);
    require(energy(left,0)>.01 && energy(left,0)>energy(left,1)*5,"left-panned decoded PCM after turning");
    frame.cameraPosition={50,0,0};music->update(frame);
    require(!music->playing(),"outside fade pauses device source");
    auto silence=device->render(4096);
    require(energy(silence,0)+energy(silence,1)<.00001,"paused device emits silence");
    frame.cameraPosition={0,0,0};music->update(frame);
    require(music->currentTrack()=="one.wav","resume preserves current recording");
    device->render(48000);music->update(frame);
    require(music->currentTrack()=="two.wav","real decoder EOF advances playlist");
    music->stop();require(!music->playing(),"backend lifecycle stop");
    std::cout<<"PASS: real WAV decoding, invalid/missing tracks, stereo PCM, pause silence, resume and EOF\n";
}
