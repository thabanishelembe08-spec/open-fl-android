#pragma once
#include <atomic>
#include <cstdint>

class TransportClock {
public:
    void configure(double sampleRate, double bpm) noexcept {
        sampleRate_.store(sampleRate > 0.0 ? sampleRate : 48000.0, std::memory_order_relaxed);
        setBpm(bpm);
    }
    void setBpm(double bpm) noexcept {
        if (bpm < 20.0) bpm = 20.0;
        if (bpm > 300.0) bpm = 300.0;
        bpm_.store(bpm, std::memory_order_relaxed);
    }
    void start() noexcept { playing_.store(true, std::memory_order_release); }
    void stop() noexcept { playing_.store(false, std::memory_order_release); }
    bool isPlaying() const noexcept { return playing_.load(std::memory_order_acquire); }
    std::uint64_t frame() const noexcept { return frame_.load(std::memory_order_acquire); }
    double beat() const noexcept { return beat_.load(std::memory_order_acquire); }
    void advance(std::uint32_t frames) noexcept {
        if (!isPlaying()) return;
        const auto total = frame_.fetch_add(frames, std::memory_order_relaxed) + frames;
        const double samplesPerBeat = sampleRate_.load(std::memory_order_relaxed) * 60.0 / bpm_.load(std::memory_order_relaxed);
        beat_.store(static_cast<double>(total) / samplesPerBeat, std::memory_order_release);
    }
private:
    std::atomic<std::uint64_t> frame_{0};
    std::atomic<double> beat_{0.0};
    std::atomic<double> sampleRate_{48000.0};
    std::atomic<double> bpm_{120.0};
    std::atomic<bool> playing_{false};
};
