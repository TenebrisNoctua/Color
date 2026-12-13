# Color
A Roblox compatible color value library for Luwow-Project.

This repository is not stand-alone. You must build it externally from within another
repository or library.

## Project Overview

This project contains the sources for Luwow Color library.

A Color is an immutable color with red, green, blue and alpha components from 0 to 1. Alpha 1 is fully opaque, and it's the default whenever a color is made without one.

The implementation lives in `ColorCore`, a small static library other libraries link to create and read colors from C++.

## Library Documentation

```luau
local Color = require("@Noctua/color")
```

### `Color.new(r: number?, g: number?, b: number?, a: number?) -> Color`

Creates a color from components between 0 and 1, each defaulting to 0. The alpha defaults to 1, fully opaque.

### `Color.fromRGB(r: number?, g: number?, b: number?, a: number?) -> Color`

Creates a color from components between 0 and 255, and an alpha between 0 and 1, fully opaque by default.

### `Color.fromHSV(h: number, s: number, v: number, a: number?) -> Color`

Creates a color from a hue, saturation and value between 0 and 1, and an alpha between 0 and 1.

### `Color.fromHex(hex: string) -> Color`

Creates a color from `"#ff8000"`, `"ff8000"` or `"f80"`, or with alpha from `"#ff800080"` or `"f808"`.

### `Color.toHSV(color: Color) -> (number, number, number)`

The same as `color:ToHSV()`.

### `color.R`, `color.G`, `color.B`, `color.A: number`

The components, read only.

### `color:Lerp(goal: Color, alpha: number) -> Color`

The color between this one (alpha 0) and goal (alpha 1), the alpha components included.

### `color:ToHSV() -> (number, number, number)` / `color:ToHex() -> string`

The hue, saturation and value, or lowercase hex digits: `"ff8000"`, or `"ff800080"` when the color isn't opaque.

## C++

```cpp
#include "ColorCore.h"

using Noctua::Colors::Color;

Noctua::Colors::registerColor(L);                        // once, in the module's initialize
Noctua::Colors::pushColor(L, Color::fromHex(0xFF8000));

Color color = Noctua::Colors::checkColor(L, 1);          // raises for anything else
uint32_t rgb = color.toHex();                           // 0xRRGGBB
uint32_t alpha = color.alphaByte();                     // 0 to 255
```

Color uses the userdata tag 122.
