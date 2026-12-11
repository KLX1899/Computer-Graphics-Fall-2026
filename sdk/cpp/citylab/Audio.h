#pragma once
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>

namespace citylab {
// Experimental engine extension, disabled at build time unless CITYLAB_AUDIO=ON.
struct AudioPlaylistOptions {
    glm::vec3 source{0, 2, 0}; // plot-local metres
    float volume = 0.65f;     // clamped to 0..1
    float referenceDistance = 8.0f;
    float fadeSeconds = 0.5f;
};
class AudioPlaylist {
public:
    virtual ~AudioPlaylist() = default;
    virtual void setEnabled(bool enabled) = 0;
    virtual void setVolume(float volume) = 0;
    virtual bool available() const = 0;
    virtual bool playing() const = 0;
    virtual std::string currentTrack() const = 0;
};
} // namespace citylab
