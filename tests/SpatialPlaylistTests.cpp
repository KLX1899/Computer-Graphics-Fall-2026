#include "engine/SpatialPlaylist.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <set>
using namespace citylab;
void require(bool ok,const char* why) { if(!ok) { std::cerr<<why<<'\n';std::exit(1); } }
struct Fake : PlaylistTransport {
    size_t count=3; std::set<size_t> active; bool eof=false; int starts=0,pauses=0,rewinds=0;
    float gain=0,pan=0;
    size_t size() const override { return count; }
    void start(size_t i) override { active.insert(i); ++starts; require(active.size()==1,"overlapping tracks"); }
    void pause(size_t i) override { active.erase(i); ++pauses; }
    void rewind(size_t) override { eof=false; ++rewinds; }
    bool ended(size_t) const override { return eof; }
    void mix(size_t,float g,float p) override { gain=g;pan=p;require(std::isfinite(g)&&g>=0&&g<=1,"invalid gain"); }
};
int main() {
    auto transport=std::make_unique<Fake>();auto* f=transport.get();
    AudioPlaylistOptions options;options.source={10,0,0};options.volume=.8f;options.fadeSeconds=.2f;
    SpatialPlaylist music(std::move(transport),{"one","two","three"},options,80,100);
    Frame frame;frame.dt=.1f;frame.cameraPosition={0,0,0};frame.cameraForward={0,0,-1};
    music.update(frame);
    require(f->starts==1 && f->gain>0 && f->gain<.8f,"entry fade");
    for(int i=0;i<30;++i)music.update(frame);
    require(f->pan>.9f,"source to listener right must pan right");
    float farGain=f->gain;
    frame.cameraPosition={10,0,0};for(int i=0;i<30;++i)music.update(frame);
    require(f->gain>farGain && f->gain>.79f,"distance attenuation");
    frame.cameraPosition={0,0,0};frame.cameraForward={0,0,1};
    for(int i=0;i<30;++i)music.update(frame);
    require(f->pan<-.9f,"turning around must reverse stereo pan");
    for(int i=0;i<3;++i) { f->eof=true;music.update(frame);require(f->active.size()==1,"EOF single voice"); }
    require(music.currentTrack()=="one"&&f->rewinds==3,"ordered playlist loops");
    frame.cameraPosition={41,0,0};music.update(frame);
    require(music.playing()&&f->gain>0,"exit must fade before pause");
    for(int i=0;i<30;++i)music.update(frame);
    require(!music.playing() && f->active.empty(),"pause outside plot");
    const int rewinds=f->rewinds;
    frame.cameraPosition={0,0,0};music.update(frame);
    require(music.playing()&&f->rewinds==rewinds,"reentry resumes without rewind");
    music.setEnabled(false);for(int i=0;i<30;++i)music.update(frame);
    require(!music.playing(),"disabled playback must stop after fade");
    music.setEnabled(true);music.setVolume(0);music.update(frame);
    require(!music.playing(),"zero volume stays paused");
    music.setVolume(.5f);music.update(frame);music.stop();
    require(!music.playing()&&f->active.empty(),"lifecycle cleanup");
    frame.cameraPosition.x=std::numeric_limits<float>::quiet_NaN();music.update(frame);
    require(!music.playing(),"nonfinite listener stays silent");
    SpatialPlaylist unavailable(nullptr,{},options,80,100);unavailable.update(frame);
    require(!unavailable.available(),"missing backend safe");
    auto single=std::make_unique<Fake>();auto* one=single.get();one->count=1;
    SpatialPlaylist solo(std::move(single),{"only"},options,80,100);
    frame.cameraPosition={0,0,0};solo.update(frame);one->eof=true;solo.update(frame);
    require(solo.currentTrack()=="only"&&one->rewinds==1&&one->active.size()==1,"single-track loop");
    std::cout<<"PASS: entry, distance, stereo orientation, sequence, loop, exit, resume, mute, cleanup, missing backend\n";
}
