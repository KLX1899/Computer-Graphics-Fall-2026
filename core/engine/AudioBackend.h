#pragma once
// Internal miniaudio device. Offline rendering exercises the same decoders and
// mixer as speaker output, without opening a physical sound device.
#include <miniaudio.h>
#include "engine/SpatialPlaylist.h"
namespace citylab {
struct AudioDevice {
    ma_engine engine{};
    bool ready=false;
    explicit AudioDevice(bool offline=false);
    ~AudioDevice();
    AudioDevice(const AudioDevice&)=delete;
    AudioDevice& operator=(const AudioDevice&)=delete;
    std::vector<float> render(size_t frames);
};
std::shared_ptr<SpatialPlaylist> makeSpatialPlaylistOnDevice(
    const std::vector<std::filesystem::path>& files,AudioPlaylistOptions options,
    float width,float depth,std::shared_ptr<AudioDevice> device);
}
