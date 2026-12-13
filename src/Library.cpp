#include "Library.h"
#include "ColorCore.h"
#include "lualib.h"

namespace Noctua::Colors {
    ILuauModule* Library::initialize(ILuauHost* host) {
        registerColor(host->getMainState());
        return new Library();
    }

    Luwow::Engine::RunMode Library::getRunMode() const {
        return LUWOW_MODULE_RUN_MODE;
    }

    static float optComponent(lua_State* L, int index) {
        return static_cast<float>(luaL_optnumber(L, index, 0));
    }

    // Alpha is from 0 to 1 in every constructor, fully opaque when it's left out
    static float optAlpha(lua_State* L, int index) {
        return static_cast<float>(luaL_optnumber(L, index, 1));
    }

    // Color.new(r, g, b, a), components from 0 to 1, each defaulting to 0, and alpha to 1
    static int color_new(lua_State* L) {
        pushColor(L, Color{ optComponent(L, 1), optComponent(L, 2), optComponent(L, 3), optAlpha(L, 4) });
        return 1;
    }

    // Color.fromRGB(r, g, b, a), components from 0 to 255, alpha from 0 to 1
    static int color_fromRGB(lua_State* L) {
        pushColor(L, Color::fromRGB(optComponent(L, 1), optComponent(L, 2), optComponent(L, 3), optAlpha(L, 4)));
        return 1;
    }

    // Color.fromHSV(h, s, v, a), components from 0 to 1
    static int color_fromHSV(lua_State* L) {
        pushColor(L, Color::fromHSV(static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)),
            static_cast<float>(luaL_checknumber(L, 3)), optAlpha(L, 4)));
        return 1;
    }

    // Color.fromHex("#ff8000"), the # is optional, three or four digits are doubled ("f80"), and two
    // more digits give the alpha ("#ff800080")
    static int color_fromHex(lua_State* L) {
        uint32_t rgba = 0;
        if (!parseHex(luaL_checkstring(L, 1), rgba)) luaL_argerror(L, 1, "expected a hex color such as \"#ff8000\" or \"#ff800080\"");
        pushColor(L, Color::fromHexAlpha(rgba));
        return 1;
    }

    // Color.toHSV(color), the same as color:ToHSV()
    static int color_toHSV(lua_State* L) {
        float h, s, v;
        checkColor(L, 1).toHSV(h, s, v);
        lua_pushnumber(L, h);
        lua_pushnumber(L, s);
        lua_pushnumber(L, v);
        return 3;
    }

    const char* Library::getModuleName() const {
        return "color";
    }

    const char* Library::getModuleAlias() const {
        return "Noctua";
    }

    static LuauExport exports[] = {
        { "new", color_new },
        { "fromRGB", color_fromRGB },
        { "fromHSV", color_fromHSV },
        { "fromHex", color_fromHex },
        { "toHSV", color_toHSV },
        { nullptr, nullptr }
    };

    const LuauExport* Library::getExports() const {
        return exports;
    }
} // namespace Noctua::Colors

LUWOW_REGISTER_MODULE(Noctua::Colors::Library)
