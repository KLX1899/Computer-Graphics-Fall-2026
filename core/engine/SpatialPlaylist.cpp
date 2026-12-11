#include "engine/SpatialPlaylist.h"
#include "engine/Log.h"
namespace citylab {
namespace {
float finiteOr(float v, float fallback) { return std::isfinite(v) ? v : fallback; }
}
SpatialPlaylist::SpatialPlaylist(std::unique_ptr<PlaylistTransport> transport, std::vector<std::string> names,
    AudioPlaylistOptions options, float width, float depth)
    : transport_(std::move(transport)), names_(std::move(names)), options_(options), width_(width), depth_(depth) {
    setVolume(options.volume);
    options_.referenceDistance = std::max(0.1f, finiteOr(options.referenceDistance,8));
    options_.fadeSeconds = std::max(0.01f, finiteOr(options.fadeSeconds,.5f));
    if (!std::isfinite(options_.source.x) || !std::isfinite(options_.source.y) || !std::isfinite(options_.source.z))
        options_.source = glm::vec3(0,2,0);
}
SpatialPlaylist::~SpatialPlaylist() { stop(); }
void SpatialPlaylist::setVolume(float volume) { options_.volume = std::clamp(finiteOr(volume,0),0.f,1.f); }
std::string SpatialPlaylist::currentTrack() const { return index_ < names_.size() ? names_[index_] : ""; }
void SpatialPlaylist::stop() {
    if (playing_) transport_->pause(index_);
    playing_ = false; gain_ = 0;
}
void SpatialPlaylist::update(const Frame& frame) {
    if (!available()) return;
    const auto eye=frame.cameraPosition;
    const bool inside=std::isfinite(eye.x) && std::isfinite(eye.y) && std::isfinite(eye.z) &&
        std::abs(eye.x)<=width_/2 && std::abs(eye.z)<=depth_/2;
    const bool audible=inside && enabled_ && options_.volume>0;
    if (!inside && !waitingLogged_) {
        log::info("audio","listener is outside the plot; walk through the gate, or run with --audio");
        waitingLogged_=true;
    }
    if (inside) waitingLogged_=false;
    const glm::vec3 delta=options_.source-eye;
    const float distance=inside ? glm::length(delta) : 0;
    const float target=audible ? options_.volume / (1+distance/options_.referenceDistance) : 0;
    const float dt=std::clamp(finiteOr(frame.dt,0),0.f,1.f);
    const float blend=1-std::exp(-dt/options_.fadeSeconds);
    gain_+=(target-gain_)*blend;
    // Right = forward x up. Flattening avoids pitch changing horizontal pan.
    glm::vec3 right{-frame.cameraForward.z,0,frame.cameraForward.x};
    const float rightLength=glm::length(right);
    float targetPan=0;
    if (inside && rightLength>.0001f && distance>.0001f)
        targetPan=glm::dot(delta/distance,right/rightLength);
    if (!std::isfinite(targetPan)) targetPan=0;
    pan_+=(std::clamp(targetPan,-1.f,1.f)-pan_)*blend;
    if (!audible && gain_<.0005f) { stop(); return; }
    if (audible && transport_->ended(index_)) {
        if (playing_) transport_->pause(index_);
        playing_=false;
        transport_->rewind(index_);
        index_=(index_+1)%transport_->size();
    }
    // Set gain before starting: there must be no full-volume first sample.
    transport_->mix(index_,gain_,pan_);
    if (audible && !playing_) {
        transport_->start(index_); playing_=true;
        log::info("audio","playing "+currentTrack());
    }
}
} // namespace citylab
