#include "engine/SpatialPlaylist.h"
#include "engine/Log.h"
#ifdef CITYLAB_AUDIO
#include "engine/AudioBackend.h"
#endif
namespace citylab {
#ifdef CITYLAB_AUDIO
AudioDevice::AudioDevice(bool offline) {
    auto config=ma_engine_config_init();
    if (offline) { config.noDevice=MA_TRUE; config.channels=2; config.sampleRate=48000; }
    ready=ma_engine_init(&config,&engine)==MA_SUCCESS;
    if (!ready) log::warn("audio","no audio device; continuing silently");
    else if (!offline) {
        const auto* device=ma_engine_get_device(&engine);
        if (device && device->pContext->backend==ma_backend_null) {
            log::warn("audio","only the silent null device is available; check your system audio output");
            ma_engine_uninit(&engine); ready=false;
        } else if (device) {
            log::info("audio",std::string("output: ")+ma_get_backend_name(device->pContext->backend)+" / "+device->playback.name);
        }
    }
}
AudioDevice::~AudioDevice() { if (ready) ma_engine_uninit(&engine); }
std::vector<float> AudioDevice::render(size_t frames) {
    std::vector<float> samples(frames*2);
    if (ready) ma_engine_read_pcm_frames(&engine,samples.data(),frames,nullptr);
    return samples;
}
namespace {
std::shared_ptr<AudioDevice> sharedDevice() {
    static std::weak_ptr<AudioDevice> device;
    auto result=device.lock();
    if (!result) { result=std::make_shared<AudioDevice>(); device=result; }
    return result;
}
class Transport final : public PlaylistTransport {
    std::shared_ptr<AudioDevice> device_;
    std::vector<std::unique_ptr<ma_sound>> sounds_;
public:
    std::vector<std::string> names;
    explicit Transport(const std::vector<std::filesystem::path>& paths, std::shared_ptr<AudioDevice> device = {}) {
        // Do not open a device at all when there are no supplied recordings.
        bool any=false;
        for (const auto& p:paths) if (!p.empty() && std::filesystem::is_regular_file(p)) any=true;
        if (!any) {
            log::info("audio","no recordings found in local-audio/<team>/; supply the playlist files");
            return;
        }
        device_=device ? std::move(device) : sharedDevice();
        if (!device_->ready) return;
        for (const auto& p:paths) {
            if (p.empty() || !std::filesystem::is_regular_file(p)) continue;
            auto sound=std::make_unique<ma_sound>();
            const auto flags=MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION;
            // Decode stereo/mono recordings and apply stereo pan in the engine.
            if (ma_sound_init_from_file(&device_->engine,p.u8string().c_str(),flags,nullptr,nullptr,sound.get())!=MA_SUCCESS) {
                log::warn("audio","cannot decode "+p.filename().string()); continue;
            }
            ma_sound_set_volume(sound.get(),0);
            ma_sound_set_pan_mode(sound.get(),ma_pan_mode_pan);
            names.push_back(p.filename().string()); sounds_.push_back(std::move(sound));
        }
        log::info("audio","loaded "+std::to_string(sounds_.size())+" playlist tracks");
    }
    ~Transport() override { for (auto& s:sounds_) ma_sound_uninit(s.get()); }
    size_t size() const override { return sounds_.size(); }
    void start(size_t i) override { ma_sound_start(sounds_[i].get()); }
    void pause(size_t i) override { ma_sound_stop(sounds_[i].get()); }
    void rewind(size_t i) override { ma_sound_seek_to_pcm_frame(sounds_[i].get(),0); }
    bool ended(size_t i) const override { return ma_sound_at_end(sounds_[i].get())==MA_TRUE; }
    void mix(size_t i,float gain,float pan) override {
        ma_sound_set_volume(sounds_[i].get(),gain); ma_sound_set_pan(sounds_[i].get(),pan);
    }
};
} // namespace
std::shared_ptr<SpatialPlaylist> makeSpatialPlaylistOnDevice(
    const std::vector<std::filesystem::path>& files,AudioPlaylistOptions options,
    float width,float depth,std::shared_ptr<AudioDevice> device) {
    auto transport=std::make_unique<Transport>(files,std::move(device));
    auto names=transport->names;
    return std::make_shared<SpatialPlaylist>(std::move(transport),std::move(names),options,width,depth);
}
#endif
std::shared_ptr<SpatialPlaylist> makeSpatialPlaylist(const std::vector<std::filesystem::path>& files,
    AudioPlaylistOptions options,float width,float depth) {
#ifdef CITYLAB_AUDIO
    auto transport=std::make_unique<Transport>(files);
    auto names=transport->names;
    return std::make_shared<SpatialPlaylist>(std::move(transport),std::move(names),options,width,depth);
#else
    (void)files;
    log::info("audio","audio was compiled OFF; run: python3 tools/citylab.py run team05 --audio");
    return std::make_shared<SpatialPlaylist>(nullptr,std::vector<std::string>{},options,width,depth);
#endif
}
} // namespace citylab
