#pragma once

// Minimal WAV writer for study programs: 32-bit float, interleaved samples.
// Written for synth-lab (our own code). MI's stmlib/utils/... wav_writer.h is MIT
// and does the same job if you want to compare.

#include <cstdint>
#include <fstream>
#include <span>
#include <stdexcept>
#include <string>

namespace study
{
    inline void writeWav (const std::string& path,
        std::span<const float> interleaved,
        std::uint16_t channels,
        std::uint32_t sampleRate)
    {
        std::ofstream out (path, std::ios::binary);
        if (! out)
            throw std::runtime_error ("cannot open " + path);

        auto u16 = [&] (std::uint16_t v) { out.write (reinterpret_cast<const char*> (&v), 2); };
        auto u32 = [&] (std::uint32_t v) { out.write (reinterpret_cast<const char*> (&v), 4); };

        constexpr std::uint16_t formatIeeeFloat = 3;
        constexpr std::uint16_t bytesPerSample = 4;
        const auto frames = static_cast<std::uint32_t> (interleaved.size() / channels);
        const auto dataBytes = static_cast<std::uint32_t> (interleaved.size() * bytesPerSample);

        out.write ("RIFF", 4);
        u32 (4 + (8 + 18) + (8 + 4) + (8 + dataBytes));
        out.write ("WAVE", 4);

        out.write ("fmt ", 4); // 18-byte fmt chunk: non-PCM formats carry cbSize
        u32 (18);
        u16 (formatIeeeFloat);
        u16 (channels);
        u32 (sampleRate);
        u32 (sampleRate * channels * bytesPerSample);
        u16 (static_cast<std::uint16_t> (channels * bytesPerSample));
        u16 (8 * bytesPerSample);
        u16 (0);

        out.write ("fact", 4); // required for non-PCM WAV
        u32 (4);
        u32 (frames);

        out.write ("data", 4);
        u32 (dataBytes);
        out.write (reinterpret_cast<const char*> (interleaved.data()), dataBytes);

        if (! out)
            throw std::runtime_error ("write failed: " + path);
    }
}
