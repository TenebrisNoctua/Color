#include "ColorCore.h"
#include "lua.h"
#include "lualib.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

namespace Noctua::Colors {
    static constexpr const char* LockedMessage = "The metatable is locked";

    // Color

    static uint32_t toByte(float value) {
        return static_cast<uint32_t>(std::lround(std::clamp(value, 0.0f, 1.0f) * 255.0f));
    }

    Color Color::fromRGB(float r, float g, float b, float a) {
        return Color{ r / 255.0f, g / 255.0f, b / 255.0f, a };
    }

    Color Color::fromHex(uint32_t rgb) {
        return fromRGB(static_cast<float>((rgb >> 16) & 0xFF), static_cast<float>((rgb >> 8) & 0xFF), static_cast<float>(rgb & 0xFF));
    }

    Color Color::fromHexAlpha(uint32_t rgba) {
        Color color = fromHex(rgba >> 8);
        color.a = static_cast<float>(rgba & 0xFF) / 255.0f;
        return color;
    }

    Color Color::fromHSV(float h, float s, float v, float a) {
        s = std::clamp(s, 0.0f, 1.0f);
        v = std::clamp(v, 0.0f, 1.0f);
        h = (h - std::floor(h)) * 6;
        int sector = static_cast<int>(h) % 6;
        float f = h - std::floor(h);
        float p = v * (1 - s);
        float q = v * (1 - s * f);
        float t = v * (1 - s * (1 - f));

        switch (sector) {
            case 0: return Color{ v, t, p, a };
            case 1: return Color{ q, v, p, a };
            case 2: return Color{ p, v, t, a };
            case 3: return Color{ p, q, v, a };
            case 4: return Color{ t, p, v, a };
            default: return Color{ v, p, q, a };
        }
    }

    uint32_t Color::toHex() const {
        return (toByte(r) << 16) | (toByte(g) << 8) | toByte(b);
    }

    uint32_t Color::alphaByte() const {
        return toByte(a);
    }

    void Color::toHSV(float& h, float& s, float& v) const {
        float high = std::max({ r, g, b });
        float low = std::min({ r, g, b });
        float delta = high - low;

        v = high;
        s = high > 0 ? delta / high : 0;
        if (delta <= 0) {
            h = 0;
            return;
        }

        if (high == r) h = std::fmod((g - b) / delta, 6.0f);
        else if (high == g) h = (b - r) / delta + 2;
        else h = (r - g) / delta + 4;
        h /= 6;
        if (h < 0) h += 1;
    }

    Color Color::lerp(const Color& goal, float alpha) const {
        return Color{ r + (goal.r - r) * alpha, g + (goal.g - g) * alpha, b + (goal.b - b) * alpha, a + (goal.a - a) * alpha };
    }

    bool parseHex(const char* text, uint32_t& rgba) {
        if (*text == '#') ++text;
        size_t length = std::strlen(text);
        if (length != 3 && length != 4 && length != 6 && length != 8) return false;

        for (size_t i = 0; i < length; ++i) {
            if (!std::isxdigit(static_cast<unsigned char>(text[i]))) return false;
        }

        char digits[9] = {};
        if (length <= 4) {
            for (size_t i = 0; i < length; ++i) digits[i * 2] = digits[i * 2 + 1] = text[i];
        } else {
            std::memcpy(digits, text, length);
        }
        // Without alpha it's opaque
        if (length == 3 || length == 6) std::memcpy(digits + 6, "ff", 2);

        rgba = static_cast<uint32_t>(std::strtoul(digits, nullptr, 16));
        return true;
    }

    // Luau

    bool isColor(lua_State* L, int index) {
        return lua_touserdatatagged(L, index, ColorTag) != nullptr;
    }

    Color checkColor(lua_State* L, int index) {
        auto* color = static_cast<Color*>(lua_touserdatatagged(L, index, ColorTag));
        if (!color) luaL_typeerror(L, index, "Color");
        return *color;
    }

    void pushColor(lua_State* L, const Color& color) {
        void* data = lua_newuserdatataggedwithmetatable(L, sizeof(Color), ColorTag);
        new (data) Color(color);
    }

    // color:Lerp(goal, alpha)
    static int color_lerp(lua_State* L) {
        pushColor(L, checkColor(L, 1).lerp(checkColor(L, 2), static_cast<float>(luaL_checknumber(L, 3))));
        return 1;
    }

    // color:ToHSV() -> (h, s, v)
    static int color_toHSV(lua_State* L) {
        float h, s, v;
        checkColor(L, 1).toHSV(h, s, v);
        lua_pushnumber(L, h);
        lua_pushnumber(L, s);
        lua_pushnumber(L, v);
        return 3;
    }

    // color:ToHex() -> "ff8000", or "ff800080" when it isn't opaque
    static int color_toHex(lua_State* L) {
        Color color = checkColor(L, 1);
        char hex[10];
        uint32_t alpha = color.alphaByte();
        if (alpha == 255) snprintf(hex, sizeof(hex), "%06x", color.toHex());
        else snprintf(hex, sizeof(hex), "%06x%02x", color.toHex(), alpha);
        lua_pushstring(L, hex);
        return 1;
    }

    static lua_CFunction findMethod(const char* name) {
        if (std::strcmp(name, "Lerp") == 0) return color_lerp;
        if (std::strcmp(name, "ToHSV") == 0) return color_toHSV;
        if (std::strcmp(name, "ToHex") == 0) return color_toHex;
        return nullptr;
    }

    static int color_index(lua_State* L) {
        Color color = checkColor(L, 1);
        const char* key = luaL_checkstring(L, 2);

        if (std::strcmp(key, "R") == 0) lua_pushnumber(L, color.r);
        else if (std::strcmp(key, "G") == 0) lua_pushnumber(L, color.g);
        else if (std::strcmp(key, "B") == 0) lua_pushnumber(L, color.b);
        else if (std::strcmp(key, "A") == 0) lua_pushnumber(L, color.a);
        else if (lua_CFunction method = findMethod(key)) lua_pushcfunction(L, method, key);
        else luaL_error(L, "%s is not a valid member of Color", key);
        return 1;
    }

    static int color_namecall(lua_State* L) {
        const char* name = lua_namecallatom(L, nullptr);
        lua_CFunction method = name ? findMethod(name) : nullptr;
        if (!method) luaL_error(L, "%s is not a valid member of Color", name ? name : "?");
        return method(L);
    }

    static int color_newindex(lua_State* L) {
        luaL_error(L, "%s cannot be assigned to, Color is immutable", luaL_checkstring(L, 2));
        return 0;
    }

    static int color_eq(lua_State* L) {
        lua_pushboolean(L, checkColor(L, 1) == checkColor(L, 2));
        return 1;
    }

    // The alpha is only shown when the color isn't opaque
    static int color_tostring(lua_State* L) {
        Color color = checkColor(L, 1);
        if (color.a == 1) lua_pushfstring(L, "%.4g, %.4g, %.4g", color.r, color.g, color.b);
        else lua_pushfstring(L, "%.4g, %.4g, %.4g, %.4g", color.r, color.g, color.b, color.a);
        return 1;
    }

    void registerColor(lua_State* L) {
        lua_getuserdatametatable(L, ColorTag);
        bool registered = !lua_isnil(L, -1);
        lua_pop(L, 1);
        if (registered) return;

        // Keeps the table in the registry, Luau doesn't keep tagged metatables alive by itself,
        // so it would be collected once no value of the type is left
        luaL_newmetatable(L, "Noctua.Color");
        lua_pushcfunction(L, color_index, "Color.__index");
        lua_setfield(L, -2, "__index");
        lua_pushcfunction(L, color_namecall, "Color.__namecall");
        lua_setfield(L, -2, "__namecall");
        lua_pushcfunction(L, color_newindex, "Color.__newindex");
        lua_setfield(L, -2, "__newindex");
        lua_pushcfunction(L, color_eq, "Color.__eq");
        lua_setfield(L, -2, "__eq");
        lua_pushcfunction(L, color_tostring, "Color.__tostring");
        lua_setfield(L, -2, "__tostring");
        lua_pushstring(L, "Color");
        lua_setfield(L, -2, "__type");
        lua_pushstring(L, LockedMessage);
        lua_setfield(L, -2, "__metatable");
        lua_setreadonly(L, -1, true);
        lua_setuserdatametatable(L, ColorTag);
    }
}
