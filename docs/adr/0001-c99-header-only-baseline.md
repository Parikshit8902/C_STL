# C99, header-only, zero-dependency baseline with an optional C11 layer

C_STL aims to be adopted by strangers the way the C++ STL is, so it must drop into any C toolchain, including older MSVC and embedded compilers. The core library therefore stays C99, header-only, and depends on nothing beyond the C standard library. Type-safe conveniences that need `_Generic` live in an optional C11 layer that is only enabled when the compiler supports it; the core API must never require it.

## Considered Options

- **Require C11**: would allow a `_Generic`-based typed API everywhere, but excludes C99-only toolchains.
- **Compiled library (`.c` + `.h`)**: allows hiding internals and smaller headers, but loses drop-in adoption.
