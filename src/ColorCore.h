#pragma once

#include <cstdint>

struct lua_State;


/*
    Color values with alpha, usable from Luau and C++ alike.
    A Color is a tagged userdata holding four floats from 0 to 1: red, green, blue and alpha.

    Every Color shares one metatable, registered once per Luau state, so creating
    one is a single allocation.
*/
namespace Noctua::Colors {
    // Userdata tag reserved for Color, below Luau's limit of 128
    inline constexpr int ColorTag = 122;

    struct Color {
        float r = 0;
        float g = 0;
        float b = 0;
        float a = 1;

        // From components between 0 and 255, alpha between 0 and 1
        static Color fromRGB(float r, float g, float b, float a = 1);
        // From 0xRRGGBB, opaque
        static Color fromHex(uint32_t rgb);
        // From 0xRRGGBBAA
        static Color fromHexAlpha(uint32_t rgba);
        // From a hue, saturation and value between 0 and 1
        static Color fromHSV(float h, float s, float v, float a = 1);

        // To 0xRRGGBB, without alpha. Components are clamped to 0..1 first.
        uint32_t toHex() const;
        // The alpha from 0 to 255
        uint32_t alphaByte() const;
        void toHSV(float& h, float& s, float& v) const;
        // Alpha is interpolated too
        Color lerp(const Color& goal, float alpha) const;

        bool operator==(const Color& other) const = default;
    };

    // Registers the Color metatable once per Luau state, calling it again does nothing
    void registerColor(lua_State* L);

    // Pushes a new Color. registerColor must have been called on the state.
    void pushColor(lua_State* L, const Color& color);

    // Whether the value at index is a Color
    bool isColor(lua_State* L, int index);

    // The Color at index, raising a type error for anything else
    Color checkColor(lua_State* L, int index);

    // Parses "#rrggbb", "rrggbb", "rgb" (each digit doubled), and with alpha "#rrggbbaa" or "rgba".
    // Gives 0xRRGGBBAA, alpha ff when it's left out. Returns false for anything else.
    bool parseHex(const char* text, uint32_t& rgba);
}
