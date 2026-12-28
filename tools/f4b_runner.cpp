// F4B runner of the FLOAT front (team). Reusable arena harness in f4b_arena.hpp.
// Verifies TIER B FLAT functions (pointer arg, fixed offset) of the float front/
// calibration against the originals. Each TIER B front has ITS own thin runner
// (this is the template); zero collision on a shared run().
//   usage: f4b_runner <exe> [N]
#include "f4b_arena.hpp"

#include "d3priv/f4b.hpp"

using namespace f4b;

namespace {

using V1 = void(MS*)(void*);
using V1R = void*(MS*)(void*);
using V2 = void(MS*)(void*, void*);
using V3 = void(MS*)(void*, void*, void*);
using V2R = void*(MS*)(void*, void*);
using V3R = void*(MS*)(void*, void*, void*);
using V4R = void*(MS*)(void*, void*, void*, void*);
using VI1 = int(MS*)(void*);
using VI2 = int(MS*)(void*, void*);
using VI3 = int(MS*)(void*, void*, void*);
using PPFP = void(MS*)(void*, void*, float, void*);  // 2 ptr + float(xmm2) + ptr
using IPPF = int(MS*)(void*, void*, float);           // 2 ptr + float(xmm2) -> int
using F1 = float(MS*)(void*);
using F2 = float(MS*)(void*, void*);
using VI1 = int(MS*)(void*);
using V4 = void(MS*)(void*, void*, void*, void*);
using V2 = void(MS*)(void*, void*);
using VI4 = int(MS*)(void*, void*, void*, void*);
using LOOKAT = void(MS*)(void*, void*, void*, void*, int);
using F3 = float(MS*)(void*, void*, void*);
using W2I = void*(MS*)(void*, void*, u32);  // 2 pointers + 1 integer by value
using GEOBAKE = void(MS*)(void*, float, float, float, float, float);  // this + 5 floats (2 on the stack)

// Float return: NaN==NaN tolerated (doc convention — NaN payload is not
// significant). Canonicalizes any NaN on BOTH sides to the same value;
// non-NaN returns are still compared bit by bit.
inline u64 fbits(float f) {
    if (std::isnan(f)) return 0x7fc00000u;
    u32 u;
    std::memcpy(&u, &f, 4);
    return u;
}

void run(long N, u64 seed) {
    {  // 0x140362a30 grid_map: void(rect*, point*, out*)
        auto o = reinterpret_cast<V3>(ar.at(0x140362a30ull));
        roda(
            "grid_map", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_grid_map(m + R0, m + R1, m + R2); return 0ull; });
    }
    {  // 0x1405aefd0 norm4: void(vec4*)
        auto o = reinterpret_cast<V1>(ar.at(0x1405aefd0ull));
        roda(
            "norm4", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0); return 0ull; },
            [&](char* m) { d3priv::f4b_norm4(m + R0); return 0ull; });
    }
    {  // 0x1404c1f70 quad_setup: void(out*, in*)
        auto o = reinterpret_cast<V2>(ar.at(0x1404c1f70ull));
        roda(
            "quad_setup", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1); return 0ull; },
            [&](char* m) { d3priv::f4b_quad_setup(m + R0, m + R1); return 0ull; });
    }
    {  // 0x14012d3d0 str_ctor: void*(obj*) — returns the pointer
        auto o = reinterpret_cast<V1R>(ar.at(0x14012d3d0ull));
        roda(
            "str_ctor", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_str_ctor(m + R0)); });
    }
    {  // 0x14057cef0 trunc_y: int(vec*)
        auto o = reinterpret_cast<VI1>(ar.at(0x14057cef0ull));
        roda(
            "trunc_y", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_trunc_y(m + R0))); });
    }
    {  // 0x140837a60 grid_index: int(grid*, point*)
        auto o = reinterpret_cast<VI2>(ar.at(0x140837a60ull));
        roda(
            "grid_index", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1))); },
            [&](char* m) {
                return static_cast<u64>(static_cast<u32>(d3priv::f4b_grid_index(m + R0, m + R1)));
            });
    }
    {  // 0x140111800 vtbl_ctor: void*(obj*)
        auto o = reinterpret_cast<V1R>(ar.at(0x140111800ull));
        roda(
            "vtbl_ctor", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_vtbl_ctor(m + R0)); });
    }
    {  // 0x140e43340 mat_inverse: void(out*, in*)
        auto o = reinterpret_cast<V2>(ar.at(0x140e43340ull));
        roda(
            "mat_inverse", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1); return 0ull; },
            [&](char* m) { d3priv::f4b_mat_inverse(m + R0, m + R1); return 0ull; });
    }
    {  // 0x140e582f0 obb_xform: void*(a*, out*, m*) — m@R2 (mulps-mem requires alignment)
        auto o = reinterpret_cast<V3R>(ar.at(0x140e582f0ull));
        roda(
            "obb_xform", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_obb_xform(m + R0, m + R1, m + R2)); });
    }
    {  // 0x140e58540 aabb_xform2: void*(a*, out*, m1*, m2*) — m1@R2, m2@R3 (aligned)
        auto o = reinterpret_cast<V4R>(ar.at(0x140e58540ull));
        roda(
            "aabb_xform2", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2, m + R3)); },
            [&](char* m) {
                return reinterpret_cast<u64>(d3priv::f4b_aabb_xform2(m + R0, m + R1, m + R2, m + R3));
            });
    }
    {  // 0x140eab4f0 aabb_minmax: void(in*, omin*, omax*)
        auto o = reinterpret_cast<V3>(ar.at(0x140eab4f0ull));
        roda(
            "aabb_minmax", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_aabb_minmax(m + R0, m + R1, m + R2); return 0ull; });
    }
    {  // 0x140eb5ff0 tri_area: float(obj*)
        auto o = reinterpret_cast<F1>(ar.at(0x140eb5ff0ull));
        roda(
            "tri_area", N, seed, [](Rng&, char*) {},
            [&](char* m) { return fbits(o(m + R0)); },
            [&](char* m) { return fbits(d3priv::f4b_tri_area(m + R0)); });
    }
    {  // 0x1407e8530 reflect: void*(_, out*, v*, q*) — arg0 ignored
        auto o = reinterpret_cast<V4R>(ar.at(0x1407e8530ull));
        roda(
            "reflect", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2, m + R3)); },
            [&](char* m) {
                return reinterpret_cast<u64>(d3priv::f4b_reflect(m + R0, m + R1, m + R2, m + R3));
            });
    }
    {  // 0x14018c1b0 dot_orient: float(a*, b*, out*)
        auto o = reinterpret_cast<F3>(ar.at(0x14018c1b0ull));
        roda(
            "dot_orient", N, seed, [](Rng&, char*) {},
            [&](char* m) { return fbits(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return fbits(d3priv::f4b_dot_orient(m + R0, m + R1, m + R2)); });
    }
    {  // 0x140eabdc0 box_scale: void(scale*, box*, out*)
        auto o = reinterpret_cast<V3>(ar.at(0x140eabdc0ull));
        roda(
            "box_scale", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_box_scale(m + R0, m + R1, m + R2); return 0ull; });
    }
    {  // 0x14092b500 init_fade: void*(out*, cfg*, u32 count) — count read from the buffer (R3) for both
        auto o = reinterpret_cast<W2I>(ar.at(0x14092b500ull));
        auto cnt = [](char* m) { u32 c; std::memcpy(&c, m + R3, 4); return c; };
        roda(
            "init_fade", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, cnt(m))); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_init_fade(m + R0, m + R1, cnt(m))); });
    }
    {  // 0x140be9ef0 struct_move: void*(dst*, src*) — ~0xc0 bytes; dst@R0, src@R3 (large regions)
        auto o = reinterpret_cast<V2R>(ar.at(0x140be9ef0ull));
        roda(
            "struct_move", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R3)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_struct_move(m + R0, m + R3)); });
    }
    {  // 0x1405a1ad0 float_to_bytes: void*(out*, in*)
        auto o = reinterpret_cast<V2R>(ar.at(0x1405a1ad0ull));
        roda(
            "float_to_bytes", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_float_to_bytes(m + R0, m + R1)); });
    }
    {  // 0x14012d070 obj_ctor: void*(obj*) — writes ~0x118 bytes; out@R0 (fits up to 0x400)
        auto o = reinterpret_cast<V1R>(ar.at(0x14012d070ull));
        roda(
            "obj_ctor", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_obj_ctor(m + R0)); });
    }
    {  // 0x140e46ca0 aabb3: void*(a*, out*, m*) — m@R2 aligned
        auto o = reinterpret_cast<V3R>(ar.at(0x140e46ca0ull));
        roda(
            "aabb3", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_aabb3(m + R0, m + R1, m + R2)); });
    }
    {  // 0x14018c0d0 lerp_norm: void(a*, b*, float t, out*) — t in xmm2 (read from the buffer for both)
        auto o = reinterpret_cast<PPFP>(ar.at(0x14018c0d0ull));
        auto tf = [](char* m) { float t; std::memcpy(&t, m + R3, 4); return t; };
        roda(
            "lerp_norm", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, tf(m), m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_lerp_norm(m + R0, m + R1, tf(m), m + R2); return 0ull; });
    }
    {  // 0x1408f4260 classify: int(a*, b*, c*) — stores float in a (R0) and returns 1..4
        auto o = reinterpret_cast<VI3>(ar.at(0x1408f4260ull));
        roda(
            "classify", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1, m + R2))); },
            [&](char* m) {
                return static_cast<u64>(static_cast<u32>(d3priv::f4b_classify(m + R0, m + R1, m + R2)));
            });
    }
    {  // 0x140d6bee0 butterfly: void(p*) in-place
        auto o = reinterpret_cast<V1>(ar.at(0x140d6bee0ull));
        roda(
            "butterfly", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0); return 0ull; },
            [&](char* m) { d3priv::f4b_butterfly(m + R0); return 0ull; });
    }
    {  // 0x1401e7250 round_scale: int(a*, b*, float scale) — scale in xmm2 (read from the buffer)
        auto o = reinterpret_cast<IPPF>(ar.at(0x1401e7250ull));
        auto sc = [](char* m) { float s; std::memcpy(&s, m + R2, 4); return s; };
        roda(
            "round_scale", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1, sc(m)))); },
            [&](char* m) {
                return static_cast<u64>(static_cast<u32>(d3priv::f4b_round_scale(m + R0, m + R1, sc(m))));
            });
    }
    {  // 0x140eae020 sphere_box: int(box*, sph*)
        auto o = reinterpret_cast<VI2>(ar.at(0x140eae020ull));
        roda(
            "sphere_box", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1))); },
            [&](char* m) {
                return static_cast<u64>(static_cast<u32>(d3priv::f4b_sphere_box(m + R0, m + R1)));
            });
    }
    {  // 0x140e62ca0 argmax_row: int(mat*, out*, v*) — mat@R2 aligned (mulps-mem), out@R0, v@R1
        auto o = reinterpret_cast<VI3>(ar.at(0x140e62ca0ull));
        roda(
            "argmax_row", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R2, m + R0, m + R1))); },
            [&](char* m) {
                return static_cast<u64>(static_cast<u32>(d3priv::f4b_argmax_row(m + R2, m + R0, m + R1)));
            });
    }
    {  // 0x14057f650 wrap_frac: float(a*, b*)
        auto o = reinterpret_cast<F2>(ar.at(0x14057f650ull));
        roda(
            "wrap_frac", N, seed, [](Rng&, char*) {},
            [&](char* m) { return fbits(o(m + R0, m + R1)); },
            [&](char* m) { return fbits(d3priv::f4b_wrap_frac(m + R0, m + R1)); });
    }
    {  // 0x140eb5130 closest_seg: float(a*, b*, out*)
        auto o = reinterpret_cast<F3>(ar.at(0x140eb5130ull));
        roda(
            "closest_seg", N, seed, [](Rng&, char*) {},
            [&](char* m) { return fbits(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return fbits(d3priv::f4b_closest_seg(m + R0, m + R1, m + R2)); });
    }
    {  // 0x140eade80 quat_rotate: void*(q*, out*, v*)
        auto o = reinterpret_cast<V3R>(ar.at(0x140eade80ull));
        roda(
            "quat_rotate", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_quat_rotate(m + R0, m + R1, m + R2)); });
    }
    {  // 0x1404fd8b0 prob_argmax: int(a*)
        auto o = reinterpret_cast<VI1>(ar.at(0x1404fd8b0ull));
        roda(
            "prob_argmax", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_prob_argmax(m + R0))); });
    }
    {  // 0x140eada30 plane_from_pts: void(out*, P*, B*, A*)
        auto o = reinterpret_cast<V4>(ar.at(0x140eada30ull));
        roda(
            "plane_from_pts", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, m + R2, m + R3); return u64{0}; },
            [&](char* m) { d3priv::f4b_plane_from_pts(m + R0, m + R1, m + R2, m + R3); return u64{0}; });
    }
    {  // 0x14057f770 wrap_frac2: float(rc*, rd*)
        auto o = reinterpret_cast<F2>(ar.at(0x14057f770ull));
        roda(
            "wrap_frac2", N, seed, [](Rng&, char*) {},
            [&](char* m) { return fbits(o(m + R0, m + R1)); },
            [&](char* m) { return fbits(d3priv::f4b_wrap_frac2(m + R0, m + R1)); });
    }
    {  // 0x1403aa220 quat_mul: void*(q1*, out*, q2*)
        auto o = reinterpret_cast<V3R>(ar.at(0x1403aa220ull));
        roda(
            "quat_mul", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_quat_mul(m + R0, m + R1, m + R2)); });
    }
    {  // 0x140eae100 capsule_sphere: int(cap*, sph*)
        auto o = reinterpret_cast<VI2>(ar.at(0x140eae100ull));
        roda(
            "capsule_sphere", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_capsule_sphere(m + R0, m + R1))); });
    }
    {  // 0x14018ad60 mat3_mul: void*(A*, out*, B*)
        auto o = reinterpret_cast<V3R>(ar.at(0x14018ad60ull));
        roda(
            "mat3_mul", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1, m + R2)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_mat3_mul(m + R0, m + R1, m + R2)); });
    }
    {  // 0x140837390 dquat_conj: void*(q*, out*)
        auto o = reinterpret_cast<V2R>(ar.at(0x140837390ull));
        roda(
            "dquat_conj", N, seed, [](Rng&, char*) {},
            [&](char* m) { return reinterpret_cast<u64>(o(m + R0, m + R1)); },
            [&](char* m) { return reinterpret_cast<u64>(d3priv::f4b_dquat_conj(m + R0, m + R1)); });
    }
    {  // 0x14018ab00 mat_to_quat: void(out*, mat*)
        auto o = reinterpret_cast<V2>(ar.at(0x14018ab00ull));
        roda(
            "mat_to_quat", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1); return u64{0}; },
            [&](char* m) { d3priv::f4b_mat_to_quat(m + R0, m + R1); return u64{0}; });
    }
    {  // 0x14059d320 dir_to_quat: void(out*, vec*)
        auto o = reinterpret_cast<V2>(ar.at(0x14059d320ull));
        roda(
            "dir_to_quat", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1); return u64{0}; },
            [&](char* m) { d3priv::f4b_dir_to_quat(m + R0, m + R1); return u64{0}; });
    }
    {  // 0x1404d2140 bigstruct_lerp: void(A*, B*, float t, out*) — t in xmm2 (read from buffer R3)
        auto o = reinterpret_cast<PPFP>(ar.at(0x1404d2140ull));
        auto tf = [](char* m) { float t; std::memcpy(&t, m + R3, 4); return t; };
        roda(
            "bigstruct_lerp", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, tf(m), m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_bigstruct_lerp(m + R0, m + R1, tf(m), m + R2); return 0ull; });
    }
    {  // 0x1403a1c40 struct_lerp17: void(A*, B*, float t, out*) — t in xmm2 (buffer R3)
        auto o = reinterpret_cast<PPFP>(ar.at(0x1403a1c40ull));
        auto tf = [](char* m) { float t; std::memcpy(&t, m + R3, 4); return t; };
        roda(
            "struct_lerp17", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, tf(m), m + R2); return 0ull; },
            [&](char* m) { d3priv::f4b_struct_lerp17(m + R0, m + R1, tf(m), m + R2); return 0ull; });
    }
    {  // 0x140eb3c10 blend_points: int(ctx*, out*, A*, B*)
        auto o = reinterpret_cast<VI4>(ar.at(0x140eb3c10ull));
        roda(
            "blend_points", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1, m + R2, m + R3))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_blend_points(m + R0, m + R1, m + R2, m + R3))); });
    }
    {  // 0x14018d2b0 build_lookat: void(out*, pos*, dir*, up*, int flag) — flag (5th arg, stack) from the buffer
        auto o = reinterpret_cast<LOOKAT>(ar.at(0x14018d2b0ull));
        auto fl = [](char* m) { int f; std::memcpy(&f, m + 0x2c0, 4); return f; };
        roda(
            "build_lookat", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, m + R1, m + R2, m + R3, fl(m)); return u64{0}; },
            [&](char* m) { d3priv::f4b_build_lookat(m + R0, m + R1, m + R2, m + R3, fl(m)); return u64{0}; });
    }
    {  // 0x140e60dd0 convex_test: int(planes*, vec*)
        auto o = reinterpret_cast<VI2>(ar.at(0x140e60dd0ull));
        roda(
            "convex_test", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_convex_test(m + R0, m + R1))); });
    }
    {  // 0x140eaf0a0 ray_cylinder: int(ray*, cyl*, out*)
        auto o = reinterpret_cast<VI3>(ar.at(0x140eaf0a0ull));
        roda(
            "ray_cylinder", N, seed, [](Rng&, char*) {},
            [&](char* m) { return static_cast<u64>(static_cast<u32>(o(m + R0, m + R1, m + R2))); },
            [&](char* m) { return static_cast<u64>(static_cast<u32>(d3priv::f4b_ray_cylinder(m + R0, m + R1, m + R2))); });
    }
    {  // 0x140d18620 geo_bake: void(this, f1,f2,f3,f5,f6) — this=R0; 5 floats from the buffer (0x10..0x20)
        auto o = reinterpret_cast<GEOBAKE>(ar.at(0x140d18620ull));
        auto a = [](char* m, int off) { float f; std::memcpy(&f, m + off, 4); return f; };
        roda(
            "geo_bake", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m + R0, a(m, 0x10), a(m, 0x14), a(m, 0x18), a(m, 0x1c), a(m, 0x20)); return u64{0}; },
            [&](char* m) { d3priv::f4b_geo_bake(m + R0, a(m, 0x10), a(m, 0x14), a(m, 0x18), a(m, 0x1c), a(m, 0x20)); return u64{0}; });
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4B float: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}
