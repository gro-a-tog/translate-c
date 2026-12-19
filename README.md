# Translate-C

This is a fork of [translate-c](https://codeberg.org/ziglang/translate-c) that
keeps it building with Zig master and fixes two translation bugs. It is
upstream commit f1e5f2a with these changes, and it depends on the
[arocc fork](https://github.com/gro-a-tog/arocc), which builds with the same
Zig. It is tested with Zig 0.18.0-dev.1823+397917c62, the minimum version in
`build.zig.zon`. Fetch the `zig-master` branch:
`zig fetch --save git+https://github.com/gro-a-tog/translate-c#zig-master`.

- **Bitwise operators in macros.** C converts the operands of `|`, `^` and `&`
  to a common type, and Zig refuses to mix signed and unsigned operands.
  Upstream emits Zig's operators unchanged, so a macro such as FFmpeg's
  `FFERRTAG` fails to compile once translated. The fork emits calls to new
  helpers, `bitOr`, `bitXor` and `bitAnd`, which apply C's usual arithmetic
  conversions.
- **Arrays in const records.** An array member of a const record, or of a
  record reached through a const pointer, is const in Zig. When such an array
  decays to a pointer, upstream's cast discards const, and Zig rejects it. The
  fork adds `@constCast`, so PipeWire's `spa/param/audio/raw-utils.h` compiles
  once translated.

A Zig package for translating C code into Zig code, intended to replace
`@cImport` and `zig translate-c`.

**This is the main branch, which tracks master branch of Zig. Other branches
track other versions of Zig.**

## Usage

Add `translate-c` to your `build.zig.zon` with this command:

```
$ zig fetch --save git+https://codeberg.org/ziglang/translate-c
info: resolved to commit 1aa9ec052415feeaa0494190ae35a94849a24399
```

Then, within your `build.zig`, write something like this:

```zig
// An abstraction to make using translate-c as simple as possible.
const Translator = @import("translate_c").Translator;

const translate_c = b.dependency("translate_c", .{});

const t: Translator = .init(translate_c, .{
    .c_source_file = b.path("to_translate.h"),
    .target = target,
    // This is the optimization mode of the C code being translated and
    // the resulting Zig code.
    .optimize = optimize,
    // more options go here (see below)
});
// If you want, you can now call methods on `Translator` to add include paths (etc).

// Depend on the translated C code as a Zig module.
some_module.addImport("translated", t.mod);
// ...or, if you want to, just use the output file directly.
const translated_to_zig: LazyPath = t.output_file;
```

For a more complete usage, take a look at the `examples/` directory.

## Options

```zig
/// If this name is given, the output file and the `Build.Step.Run` will be named after it.
name: ?[]const u8 = null,
/// Makes the translated module link to the provided system libraries, and
/// includes any corresponding library headers during translation.
link_system_libs: []const LinkSystemLib = &.{},

/// Should static functions be translated as pub.
pub_static: ?bool = null,
/// Should function bodies be translated.
func_bodies: ?bool = null,
/// Should literals that were expanded from macros be translated as uses of those macros.
keep_macro_literals: ?bool = null,
/// Should struct fields be default initalized.
default_init: ?bool = null,
/// Control when to treat a trailing array as a flexible array member.
/// Mirrors the -fstrict-flex-arrays=<n> compiler flag.
strict_flex_arrays: StrictFlexArraysLevel,
/// Override `char` signedness both in the C frontend and in translate-c.
char_signedness: ?std.builtin.Signedness = .unsigned,
/// Extra arguments passed to Aro
extra_args: []const []const u8 = &.{},

pub const StrictFlexArraysLevel = enum {
    /// Any trailing array member is a flexible array.
    @"0",
    /// Trailing arrays of size 0, 1, or undefined are flexible.
    @"1",
    /// Trailing arrays of size 0 or undefined are flexible (default).
    @"2",
    /// Only trailing arrays of undefined size are flexible.
    @"3",
};
```
