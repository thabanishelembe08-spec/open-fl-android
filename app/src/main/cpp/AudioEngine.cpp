#include "AudioEngine.h"
#include <algorithm>

bool AudioEngine::start() {
    oboe::AudioStreamBuilder builder;
    builder.setDirection(oboe::Direction::Output)
        ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
        ->setSharingMode(oboe::SharingMode::Exclusive)
        ->setFormat(oboe::AudioFormat::Float)
        ->setChannelCount(oboe::ChannelCount::Stereo)
        ->setDataCallback(this)
        ->setErrorCallback(this);
    const auto result = builder.openStream(stream_);
    if (result != oboe::Result::OK || !stream_) return false;
    gains_.fill(1.0F);
    muted_.fill(false);
    solo_.fill(false);
    transport_.configure(stream_->getSampleRate(), 120.0);
    return stream_->requestStart() == oboe::Result::OK;
}

void AudioEngine::shutdown() {
    if (stream_) { stream_->stop(); stream_->close(); stream_.reset(); }
    transport_.stop();
}

void AudioEngine::applyCommands() noexcept {
    Command command;
    while (commands_.pop(command)) {
        switch (command.type) {
            case CommandType::SetGain: if (command.track < kMaxTracks) gains_[command.track] = std::max(0.0F, command.value); break;
            case CommandType::SetMute: if (command.track < kMaxTracks) muted_[command.track] = command.value != 0.0F; break;
            case CommandType::SetSolo: if (command.track < kMaxTracks) solo_[command.track] = command.value != 0.0F; break;
            case CommandType::Play: transport_.start(); break;
            case CommandType::Stop: transport_.stop(); break;
            case CommandType::SetTempo: transport_.setBpm(command.value); break;
        }
    }
}

void AudioEngine::mixTrack(const float* input, float* output, std::uint32_t frames,
                           std::uint8_t track, bool anySolo) const noexcept {
    if (input == nullptr || output == nullptr || track >= kMaxTracks || muted_[track] ||
        (anySolo && !solo_[track])) return;
    const float gain = gains_[track];
    const auto sampleCount = static_cast<std::size_t>(frames) * 2U;
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        output[sample] += input[sample] * gain;
    }
}

oboe::DataCallbackResult AudioEngine::onAudioReady(oboe::AudioStream*, void* audioData, std::int32_t frames) {
    applyCommands();
    auto* output = static_cast<float*>(audioData);
    bool anySolo = false;
    for (const bool value : solo_) anySolo = anySolo || value;
    // Clear the stereo master bus; clip/source renderers add their tracks with mixTrack().
    std::fill(output, output + static_cast<std::size_t>(frames) * 2U, 0.0F);
    (void) anySolo;
    transport_.advance(static_cast<std::uint32_t>(frames));
    return oboe::DataCallbackResult::Continue;
}

void AudioEngine::onErrorAfterClose(oboe::AudioStream*, oboe::Result) { transport_.stop(); }
