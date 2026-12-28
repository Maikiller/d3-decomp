// PURAS-CORE: apoio interno dos lotes (leitura/escrita crua por offset e as
// instrucoes min/max do SSE). So para uso dentro de src/portable.
#ifndef D3PRIV_CORE_APOIO_HPP
#define D3PRIV_CORE_APOIO_HPP

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace d3priv {
namespace core {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T le(const void* p, i64 o = 0) noexcept {
    T v;
    std::memcpy(&v, static_cast<const char*>(p) + o, sizeof v);
    return v;
}
template <class T>
inline void gr(void* p, i64 o, T v) noexcept {
    std::memcpy(static_cast<char*>(p) + o, &v, sizeof v);
}
inline float F(const void* p, i64 o = 0) noexcept { return le<float>(p, o); }
inline u32 D(const void* p, i64 o = 0) noexcept { return le<u32>(p, o); }
inline void W(void* p, i64 o, float v) noexcept { gr<float>(p, o, v); }
inline u8* desl(void* p, i64 o) noexcept { return static_cast<u8*>(p) + o; }
inline const u8* desl(const void* p, i64 o) noexcept { return static_cast<const u8*>(p) + o; }

// minss / maxss: devolvem o 2o operando quando nao ordenado
inline float mins(float a, float b) noexcept { return a < b ? a : b; }
inline float maxs(float a, float b) noexcept { return a > b ? a : b; }
// ucomiss + jne, sem jp: NaN conta como igual
inline bool difere(float a, float b) noexcept { return a < b || a > b; }

// 0x3d430c31, a constante do exe para 1/21
inline float f_1_21() noexcept {
    const u32 b = 0x3d430c31u;
    return le<float>(&b);
}
// finalizador de 64 bits do MurmurHash3
inline u64 fmix64(u64 k) noexcept {
    k = (k >> 33 ^ k) * 0xff51afd7ed558ccdull;
    k = (k >> 33 ^ k) * 0xc4ceb9fe1a85ec53ull;
    return k >> 33 ^ k;
}

}  // namespace core
}  // namespace d3priv

#endif
