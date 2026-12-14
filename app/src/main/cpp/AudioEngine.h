#pragma once
#include "LockFreeQueue.h"
#include "TransportClock.h"
#include <oboe/Oboe.h>
#include <array>
#include <atomic>
#include <cstdint>

class AudioEngine final : public oboe::AudioStreamDataCallback, public oboe::AudioStreamErrorCallback {
public:
    static constexpr std::size_t kMaxTracks = 16;
    enum class CommandType : std::uint8_t { SetGain, SetMute, SetSolo, Play, Stop, SetTempo };
    struct Command { CommandType type{}; std::uint8_t track{}; float value{}; };

    bool start();
    void shutdown();
    bool enqueue(const Command& command) noexcept { return commands_.push(command); }
    // Audio sources call this from the render callback to accumulate one track into the bus.
    void mixTrack(const float* input, float* output, std::uint32_t frames, std::uint8_t track,
                  bool anySolo) const noexcept;
    TransportClock& transport() noexcept { return transport_; }
    oboe::DataCallbackResult onAudioReady(oboe::AudioStream*, void*, std::int32_t) override;
    void onErrorAfterClose(oboe::AudioStream*, oboe::Result) override;
private:
    void applyCommands() noexcept;
    std::shared_ptr<oboe::AudioStream> stream_;
    LockFreeQueue<Command, 256> commands_;
    std::array<float, kMaxTracks> gains_{};
    std::array<bool, kMaxTracks> muted_{};
    std::array<bool, kMaxTracks> solo_{};
    TransportClock transport_;
};
