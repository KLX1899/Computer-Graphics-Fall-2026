#pragma once
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include "citylab/Audio.h"
#include "citylab/Zone.h"

namespace citylab {
// Separates playlist policy from the device, so entry, fades and ordering are testable.
class PlaylistTransport {
public:
    virtual ~PlaylistTransport() = default;
    virtual size_t size() const = 0;
    virtual void start(size_t track) = 0;
    virtual void pause(size_t track) = 0; // preserves the decoder cursor
    virtual void rewind(size_t track) = 0;
    virtual bool ended(size_t track) const = 0;
    virtual void mix(size_t track, float gain, float pan) = 0;
};
class SpatialPlaylist final : public AudioPlaylist {
public:
    SpatialPlaylist(std::unique_ptr<PlaylistTransport> transport, std::vector<std::string> names,
                    AudioPlaylistOptions options, float width, float depth);
    ~SpatialPlaylist() override;
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    void setVolume(float volume) override;
    bool available() const override { return transport_ && transport_->size() != 0; }
    bool playing() const override { return playing_; }
    std::string currentTrack() const override;
    void update(const Frame& frame);
    void stop(); // immediate lifecycle cleanup on failure/restart/shutdown
private:
    std::unique_ptr<PlaylistTransport> transport_;
    std::vector<std::string> names_;
    AudioPlaylistOptions options_;
    float width_, depth_, gain_ = 0, pan_ = 0;
    size_t index_ = 0;
    bool enabled_ = true, playing_ = false, waitingLogged_ = false;
};
// A single lazily opened device is shared by all sources. Missing files/device
// return an unavailable playlist. No networking or subprocesses are involved.
std::shared_ptr<SpatialPlaylist> makeSpatialPlaylist(const std::vector<std::filesystem::path>& files,
    AudioPlaylistOptions options, float width, float depth);
} // namespace citylab
