#pragma once
#include <algorithm>
#include <cmath>

namespace crt {
struct preset { const char *name; float gamma; float m[9]; };   // (gamma 0: sRGB's curve)
// Dan Mons' colour_matrix_adaptations, as Supermodel's and VF3 Recomp's
inline const preset PRESETS[] = {
	{ "Off", 0, { 1, 0, 0, 0, 1, 0, 0, 0, 1 } },
	{ "Sega arcade (ARI, 9300 K)", 2.5f, { 1.3272128f, -0.3802109f, -0.1003608f, -0.0241849f, 0.9544506f, 0.0807359f, -0.0239586f, -0.0409736f, 1.4076564f } },
	{ "Sony PVM-20M2U (9300 K)", 2.25f, { 0.9241392f, -0.0690701f, -0.0084279f, 0.0231962f, 0.9729222f, 0.0148832f, -0.0054876f, 0.0098221f, 1.3383897f } },
	{ "BT.601 NTSC (9300 K, Japan)", 0, { 0.7822491f, 0.0506169f, 0.0137752f, 0.0147969f, 0.9741745f, 0.0220302f, -0.0013501f, -0.0044077f, 1.3484820f } },
	{ "BT.601 NTSC (6500 K, US)", 0, { 0.9395421f, 0.0501814f, 0.0102766f, 0.0177722f, 0.9657929f, 0.0164349f, -0.0016216f, -0.0043697f, 1.0059913f } },
	{ "BT.601 PAL (6500 K, Europe, Australia)", 0, { 1.0440432f, -0.0440432f, 0, 0, 1, 0, 0, 0.0117934f, 0.9882066f } },
};
constexpr int N_PRESETS = int(sizeof PRESETS / sizeof PRESETS[0]);
// Upstream brightness 50–150 and gamma 50–200; both change in 5-point steps.
constexpr int BRIGHT_MIN = 50, BRIGHT_MAX = 150, GAMMA_MIN = 50, GAMMA_MAX = 200;

inline bool colour_adjusted(int preset_i, int bright, int gamma)
{
    return preset_i > 0 || bright != 100 || gamma != 100;
}

inline void colour_uniforms(int preset_i, int bright, int gamma, float (&u)[12])
{
    const preset &p = PRESETS[std::clamp(preset_i, 0, N_PRESETS - 1)];
    const float k = std::pow(bright / 100.0f, 2.2f);
    float g = p.gamma;
    if (gamma != 100) g = (g > 0 ? g : 2.2f) / (gamma / 100.0f);
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) u[4 * row + col] = k * p.m[3 * row + col];
        u[4 * row + 3] = row == 0 ? g : 0.0f;
    }
}
} // namespace crt
