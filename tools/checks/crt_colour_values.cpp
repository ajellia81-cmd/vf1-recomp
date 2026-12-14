#include "../../src/host/crt_colour_values.h"
#include <cassert>

namespace {
float output(float srgb, const float (&v)[12], int row)
{
    const float p = v[3] > 0.0f ? std::pow(srgb, v[3]) :
        srgb <= 0.04045f ? srgb / 12.92f : std::pow((srgb + 0.055f) / 1.055f, 2.4f);
    const int i = 4 * row;
    const float l = std::clamp(p * (v[i] + v[i + 1] + v[i + 2]), 0.0f, 1.0f);
    return l <= 0.0031308f ? 12.92f * l : 1.055f * std::pow(l, 1.0f / 2.4f) - 0.055f;
}
bool near(float a, float b) { return std::abs(a - b) < 0.0001f; }
}

int main()
{
    static_assert(crt::BRIGHT_MIN == 50 && crt::BRIGHT_MAX == 150);
    static_assert(crt::GAMMA_MIN == 50 && crt::GAMMA_MAX == 200);
    assert(!crt::colour_adjusted(0, 100, 100));
    assert(crt::colour_adjusted(0, 95, 100));
    assert(crt::colour_adjusted(0, 100, 105));
    assert(crt::colour_adjusted(1, 100, 100));
    float neutral[12], darker[12], brighter[12], gamma[12], preset[12];
    crt::colour_uniforms(0, 100, 100, neutral);
    crt::colour_uniforms(0, 50, 100, darker);
    crt::colour_uniforms(0, 150, 100, brighter);
    crt::colour_uniforms(0, 100, 150, gamma);
    crt::colour_uniforms(1, 100, 100, preset);
    assert(near(output(0.4f, neutral, 0), 0.4f));
    assert(output(0.4f, darker, 0) < 0.4f && output(0.4f, brighter, 0) > 0.4f);
    assert(near(brighter[0], std::pow(1.5f, 2.2f)));
    assert(near(gamma[3], 2.2f / 1.5f));
    assert(output(0.4f, gamma, 0) > 0.4f && near(output(0.0f, gamma, 0), 0.0f) && near(output(1.0f, gamma, 0), 1.0f));
    assert(!near(output(0.4f, preset, 0), output(0.4f, preset, 2)));
}
