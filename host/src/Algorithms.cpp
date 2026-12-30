#include "Algorithms.hpp"
#include <cmath>
#include <complex>
#include <iostream>
#include <vector>

namespace audioled::algorithms {
    void DiscreteFourierTransform(std::span<const float> samples, std::span<float> output) {
        const size_t N = samples.size();
        const size_t nyquist = N / 2 + 1;

        for (size_t k = 0; k < nyquist; ++k) {
            float re{}, im{};
            for (size_t n = 0; n < N; ++n) {
                float phi = static_cast<float>(k) * static_cast<float>(n) / static_cast<float>(N) * 2.f * std::numbers::pi;
                re += samples[n] * std::cos(phi);
                im -= samples[n] * std::sin(phi);
            }
            output[k] = std::sqrt(re * re + im * im) / static_cast<float>(N);
            if (k > 0 && k < N / 2) {
                output[k] *= 2.f;
            }
        }
    }

    static std::vector<std::complex<float>> FastFourierTransform(std::span<const float> samples) {
        const size_t N = samples.size();
        const size_t M = N / 2;

        if (N == 0) {
            return {};
        }

        if (N == 1) {
            return {std::complex{samples[0], 0.f}};
        }

        if (!std::has_single_bit(N)) {
            throw std::runtime_error("Samples size must be a multiple of 2!");
        }

        std::vector<float> odd(M);
        std::vector<float> even(M);

        for (size_t i = 0; i < M; ++i) {
            even[i] = samples[i * 2];
            odd[i] = samples[i * 2 + 1];
        }

        std::vector<std::complex<float>> E = FastFourierTransform(even);
        std::vector<std::complex<float>> O = FastFourierTransform(odd);
        std::vector<std::complex<float>> X(N);

        for (size_t k = 0; k < M; ++k) {
            float phi = std::numbers::pi * 2.f * k / static_cast<float>(N);
            std::complex twiddleFactor = {std::cos(phi), -std::sin(phi)};
            X[k] = E[k] + twiddleFactor * O[k];
            X[k + M] = E[k] - twiddleFactor * O[k];
        }

        return X;
    }

    void FastFourierTransform(std::span<const float> samples, std::span<float> output) {
        auto z = FastFourierTransform(samples);
        const size_t N = z.size();
        const size_t nyquist = N / 2 + 1;
        for (size_t k = 0; k < nyquist; ++k) {
            output[k] = std::sqrt(z[k].real() * z[k].real() + z[k].imag() * z[k].imag()) / static_cast<float>(N);
            if (k > 0 && k < N / 2) {
                output[k] *= 2.f;
            }
        }
    }

    float QuadraticMean(std::span<const float> samples) {
        float loudness = 0.f;
        for (const float& sample : samples) {
            loudness += sample * sample;
        }
        loudness = std::sqrt(loudness / static_cast<float>(samples.size()));
        return loudness;
    }
}
