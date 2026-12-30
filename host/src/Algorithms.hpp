#pragma once
#include <span>

namespace audioled::algorithms {

    void DiscreteFourierTransform(std::span<const float> samples, std::span<float> output);
    void FastFourierTransform(std::span<const float> samples, std::span<float> output);
    float QuadraticMean(std::span<const float> samples);

}
