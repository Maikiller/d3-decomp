// F4B runner da frente TIER B FLAT int — LOTE A (primeiras ~56 do pool int).
// Molde: harness arena reusável em f4b_arena.hpp. Auto-contido (zero colisão
// com as outras frentes: edite SÓ este arquivo e o CSV docs/data/f4b-flat-int.csv).
//
// COMO ADICIONAR UMA FUNÇÃO (pool: docs/data/f4b-flat-int.csv, metade de cima):
//  1. objdump da função (via .pdata begin/end) e decodifique a semântica.
//  2. reimplemente PORTÁVEL em C++ aqui (função estática local reimpl_<nome>).
//     Regra anti-cheat: nada de chamar a original / inline asm / truque. Ordem FP
//     = ordem do disassembly. Para int, comparação estrita.
//  3. acrescente um bloco em run() chamando roda(...) com original vs reimpl.
//  4. compile (cmake --build build --target f4b_int_a_runner) e rode como d3rea;
//     só marque status=feito no CSV quando difs=0 em 3 sementes.
//   uso: f4b_int_a_runner <exe> [N]
#include "f4b_arena.hpp"

using namespace f4b;

namespace {

using V1 = void(MS*)(void*);
using V1R = void*(MS*)(void*);
using V2V = void*(MS*)(void*, u64);
using VB2 = u8(MS*)(void*, void*);

// ---- reimpls portáveis ----

inline void wq(char* p, int off, u64 v) { std::memcpy(p + off, &v, 8); }
inline void wd(char* p, int off, u32 v) { std::memcpy(p + off, &v, 4); }
inline void wb(char* p, int off, u8 v) { std::memcpy(p + off, &v, 1); }
inline u64 rq(const char* p, int off) { u64 v; std::memcpy(&v, p + off, 8); return v; }
inline u64 end_de(const void* p) { return reinterpret_cast<u64>(p); }

// lea rax,[rip+VA]; mov [rcx+OFF],rax
template <u64 VA, int OFF = 0>
void reimpl_vtbl1(char* p) { wq(p, OFF, end_de(ar.at(VA))); }
// duas gravações de vtable em sequência (derivada -> base)
template <u64 VA1, u64 VA2>
void reimpl_vtbl2(char* p) {
    wq(p, 0, end_de(ar.at(VA1)));
    wq(p, 0, end_de(ar.at(VA2)));
}
template <u64 VA1, u64 VA2>
char* reimpl_vtbl2_ret(char* p) {
    reimpl_vtbl2<VA1, VA2>(p);
    return p;
}

char* reimpl_zero_8_ret(char* p) { wq(p, 0x8, 0); return p; }
char* reimpl_zero_0_ret(char* p) { wq(p, 0x0, 0); return p; }
void reimpl_zero_20_18(char* p) { wq(p, 0x20, 0); wq(p, 0x18, 0); }
void reimpl_zero_30_18(char* p) { wq(p, 0x30, 0); wq(p, 0x18, 0); }
void reimpl_zero_8_0(char* p) { wq(p, 0x8, 0); wq(p, 0x0, 0); }
char* reimpl_self_0_8(char* p) { wq(p, 0x0, end_de(p)); wq(p, 0x8, end_de(p)); return p; }
char* reimpl_zero_0_8_ret(char* p) { wq(p, 0x0, 0); wq(p, 0x8, 0); return p; }
void reimpl_zero_250_238_218(char* p) { wq(p, 0x250, 0); wq(p, 0x238, 0); wq(p, 0x218, 0); }
void reimpl_zero_40_28_10(char* p) { wq(p, 0x40, 0); wq(p, 0x28, 0); wq(p, 0x10, 0); }
// setne al: só o byte baixo do retorno é definido
u8 reimpl_ne_q(const char* a, const char* b) { return rq(a, 0) != rq(b, 0); }
char* reimpl_zera_bytes_0_50(char* p) { wb(p, 0x0, 0); wb(p, 0x50, 0); return p; }
void reimpl_vazio_c(char* p) {
    wd(p, 0x8, 0);
    wq(p, 0x0, end_de(p + 0xc));
    wq(p, 0x0, 0);
}
char* reimpl_zero_8_10_18(char* p) { wq(p, 0x8, 0); wq(p, 0x10, 0); wq(p, 0x18, 0); return p; }
char* reimpl_zero_0_8_10(char* p) { wq(p, 0x0, 0); wq(p, 0x8, 0); wq(p, 0x10, 0); return p; }
char* reimpl_zz_rdx10(char* p, u64 rdx) { wq(p, 0x0, 0); wq(p, 0x8, 0); wq(p, 0x10, rdx); return p; }
char* reimpl_vtbl_byte(char* p) {
    wq(p, 0x0, end_de(ar.at(0x140fc8dd8ull)));
    wb(p, 0x8, 4);
    wq(p, 0x0, end_de(ar.at(0x140fc8e08ull)));
    return p;
}
char* reimpl_zero_q3_d18(char* p) {
    wq(p, 0x0, 0); wq(p, 0x8, 0); wq(p, 0x10, 0); wd(p, 0x18, 0);
    return p;
}
char* reimpl_zero_q4(char* p) {
    wq(p, 0x0, 0); wq(p, 0x8, 0); wq(p, 0x10, 0); wq(p, 0x18, 0);
    return p;
}
char* reimpl_zero_8_18_d20(char* p) {
    wq(p, 0x8, 0); wq(p, 0x10, 0); wq(p, 0x18, 0); wd(p, 0x20, 0);
    return p;
}
char* reimpl_max_int(char* p) {
    wq(p, 0x8, 0); wq(p, 0x10, 0); wq(p, 0x18, 0); wq(p, 0x0, 0x7fffffffull);
    return p;
}
char* reimpl_zero_q3_edx(char* p, u64 rdx) {
    wq(p, 0x0, 0); wq(p, 0x8, 0); wq(p, 0x10, 0); wd(p, 0x18, static_cast<u32>(rdx));
    return p;
}
template <u64 VA1, u64 VA2>
char* reimpl_vtbl2_rdx(char* p, u64 rdx) {
    reimpl_vtbl2<VA1, VA2>(p);
    wq(p, 0x8, rdx);
    return p;
}
char* reimpl_hdr8_um(char* p) {
    wq(p, 0x0, 8); wq(p, 0x10, 0); wq(p, 0x8, 0); wd(p, 0x18, 0x3f800000);
    return p;
}
char* reimpl_lista_self(char* p) {
    wq(p, 0x0, 0); wq(p, 0x8, end_de(p)); wq(p, 0x10, end_de(p)); wq(p, 0x18, 0);
    return p;
}
void reimpl_dec_zera(char* p) {
    const u64 v = rq(p, 0x140) - 1;
    wq(p, 0x140, v);
    if (v == 0) { wq(p, 0x158, 0); wq(p, 0x170, 0); wq(p, 0x188, 0); }
}

// ---- comparação estrita ----
// roda() tolera NaN==NaN em palavras de 4 bytes; int exige byte a byte, então
// cada lado devolve um hash (FNV-1a) do retorno + buffer inteiro.
u64 estrito(const char* m, u64 ret) {
    u64 h = 0xcbf29ce484222325ull ^ ret;
    h *= 0x100000001b3ull;
    for (int i = 0; i < kBuf; i++) h = (h ^ static_cast<u8>(m[i])) * 0x100000001b3ull;
    return h;
}
// Ponteiros p/ dentro do próprio buffer (self) -> offset, pois os lados diferem.
void norm_self(char* m) {
    const u64 b = end_de(m);
    for (int k = 0; k < kBuf; k += 8) {
        const u64 v = rq(m, k);
        if (v >= b && v < b + kBuf) wq(m, k, v - b);
    }
}
u64 fecha(char* m, const void* ret) {
    const u64 b = end_de(m), r = end_de(ret);
    norm_self(m);
    return estrito(m, (r >= b && r < b + kBuf) ? r - b : r);
}
u64 fecha(char* m) {
    norm_self(m);
    return estrito(m, 0);
}

// void(obj*)
void caso_void(long N, u64 seed, const char* nome, u64 va, void (*nv)(char*)) {
    auto o = reinterpret_cast<V1>(ar.at(va));
    roda(
        nome, N, seed, [](Rng&, char*) {},
        [&](char* m) { o(m + R0); return fecha(m); },
        [&](char* m) { nv(m + R0); return fecha(m); });
}
// void*(obj*)
void caso_ret(long N, u64 seed, const char* nome, u64 va, char* (*nv)(char*)) {
    auto o = reinterpret_cast<V1R>(ar.at(va));
    roda(
        nome, N, seed, [](Rng&, char*) {},
        [&](char* m) { const void* r = o(m + R0); return fecha(m, r); },
        [&](char* m) { const void* r = nv(m + R0); return fecha(m, r); });
}
// void*(obj*, valor) — rdx é valor (não ponteiro), sorteado do buffer em R2
void caso_val(long N, u64 seed, const char* nome, u64 va, char* (*nv)(char*, u64)) {
    auto o = reinterpret_cast<V2V>(ar.at(va));
    roda(
        nome, N, seed, [](Rng& r, char* m) { wq(m, R2, r.g()); },
        [&](char* m) { const void* r = o(m + R0, rq(m, R2)); return fecha(m, r); },
        [&](char* m) { const void* r = nv(m + R0, rq(m, R2)); return fecha(m, r); });
}
// obj grande: offsets passam de kBuf. O objeto começa 0x100 antes da janela
// comparada; o prefixo é sentinela e não pode ser tocado.
template <class F>
u64 janela(char* m, F f) {
    constexpr int kPre = 0x100;
    alignas(16) char obj[kPre + kBuf];
    std::memset(obj, 0xcc, kPre);
    std::memcpy(obj + kPre, m, kBuf);
    f(obj);
    std::memcpy(m, obj + kPre, kBuf);
    u64 sujo = 0;
    for (int i = 0; i < kPre; i++) sujo += static_cast<u8>(obj[i]) != 0xcc;
    return estrito(m, sujo);
}

void run(long N, u64 seed) {
    caso_void(N, seed, "vtbl_140188040", 0x140188040ull, reimpl_vtbl1<0x140fce828ull>);
    caso_void(N, seed, "vtbl_140591630", 0x140591630ull, reimpl_vtbl1<0x140fce620ull>);
    caso_ret(N, seed, "zero8_1405a2160", 0x1405a2160ull, reimpl_zero_8_ret);
    caso_void(N, seed, "vtbl_1408b3840", 0x1408b3840ull, reimpl_vtbl1<0x1410dd858ull>);
    caso_void(N, seed, "vtbl_14091b200", 0x14091b200ull, reimpl_vtbl1<0x141125308ull>);
    caso_ret(N, seed, "zero0_140ab7eb0", 0x140ab7eb0ull, reimpl_zero_0_ret);
    caso_void(N, seed, "vtbl_140abef40", 0x140abef40ull, reimpl_vtbl1<0x1410ba848ull>);
    caso_void(N, seed, "vtbl_140b8e3c0", 0x140b8e3c0ull, reimpl_vtbl1<0x141171df0ull>);
    caso_void(N, seed, "vtbl_140e31790", 0x140e31790ull, reimpl_vtbl1<0x1412033e0ull>);
    caso_void(N, seed, "vtbl_140e44c30", 0x140e44c30ull, reimpl_vtbl1<0x141204738ull>);
    caso_void(N, seed, "zero_1404f72f0", 0x1404f72f0ull, reimpl_zero_20_18);
    caso_void(N, seed, "zero_140567660", 0x140567660ull, reimpl_zero_30_18);
    caso_void(N, seed, "zero_14072df60", 0x14072df60ull, reimpl_zero_8_0);
    caso_ret(N, seed, "self_140b7dc20", 0x140b7dc20ull, reimpl_self_0_8);
    caso_void(N, seed, "vtbl2_14012ebc0", 0x14012ebc0ull, reimpl_vtbl2<0x140fc8e68ull, 0x140fc8dd8ull>);
    caso_void(N, seed, "vtbl2_14012ec70", 0x14012ec70ull, reimpl_vtbl2<0x140fc8e08ull, 0x140fc8dd8ull>);
    caso_void(N, seed, "vtbl2_14012ee50", 0x14012ee50ull, reimpl_vtbl2<0x140fc8e38ull, 0x140fc8dd8ull>);
    caso_ret(N, seed, "zero_140146900", 0x140146900ull, reimpl_zero_0_8_ret);
    caso_void(N, seed, "vtbl2_140175e50", 0x140175e50ull, reimpl_vtbl2<0x140fcdfb0ull, 0x140fc8060ull>);
    caso_void(N, seed, "vtbl2_140180790", 0x140180790ull, reimpl_vtbl2<0x140fce668ull, 0x140fce620ull>);
    {  // 0x1401b30d0: void(obj*) com offsets 0x218..0x250
        auto o = reinterpret_cast<V1>(ar.at(0x1401b30d0ull));
        roda(
            "zero_1401b30d0", N, seed, [](Rng&, char*) {},
            [&](char* m) { return janela(m, [&](char* p) { o(p); }); },
            [&](char* m) { return janela(m, [](char* p) { reimpl_zero_250_238_218(p); }); });
    }
    caso_void(N, seed, "vtbl2_1401bbec0", 0x1401bbec0ull, reimpl_vtbl2<0x140fe5c58ull, 0x140fe5c18ull>);
    {  // 0x1401bf7a0: u8(u64*, u64*) — metade iguais, parte difere em 1 bit
        auto o = reinterpret_cast<VB2>(ar.at(0x1401bf7a0ull));
        roda(
            "ne_1401bf7a0", N, seed,
            [](Rng& r, char* m) {
                const u64 k = r.g() % 4;
                if (k < 3) wq(m, R1, rq(m, R0) ^ (k == 2 ? 1ull << (r.g() % 64) : 0ull));
            },
            [&](char* m) { const u8 r = o(m + R0, m + R1); return estrito(m, r); },
            [&](char* m) { const u8 r = reimpl_ne_q(m + R0, m + R1); return estrito(m, r); });
    }
    caso_void(N, seed, "zero_1401d3a90", 0x1401d3a90ull, reimpl_zero_40_28_10);
    caso_void(N, seed, "vtbl2_1409f6b70", 0x1409f6b70ull, reimpl_vtbl2<0x141142768ull, 0x140fe5c18ull>);
    caso_void(N, seed, "vtbl2_140b04fc0", 0x140b04fc0ull, reimpl_vtbl2<0x141167398ull, 0x141162f58ull>);
    caso_void(N, seed, "vtbl2_140b8cfc0", 0x140b8cfc0ull, reimpl_vtbl2<0x141171c00ull, 0x1411701b8ull>);
    caso_void(N, seed, "vtbl2_140bb4780", 0x140bb4780ull, reimpl_vtbl2<0x141176f00ull, 0x141175f68ull>);
    caso_void(N, seed, "vtbl2_140bdc210", 0x140bdc210ull, reimpl_vtbl2<0x14117a8d8ull, 0x14117a8b0ull>);
    caso_ret(N, seed, "bytes_140de4410", 0x140de4410ull, reimpl_zera_bytes_0_50);
    caso_void(N, seed, "vtbl2_140e66260", 0x140e66260ull, reimpl_vtbl2<0x141207478ull, 0x141204738ull>);
    caso_void(N, seed, "vtbl10_140e80920", 0x140e80920ull, reimpl_vtbl1<0x141204738ull, 0x10>);
    caso_void(N, seed, "vazio_1402d9d90", 0x1402d9d90ull, reimpl_vazio_c);
    caso_ret(N, seed, "zero_140419a10", 0x140419a10ull, reimpl_zero_8_10_18);
    caso_ret(N, seed, "zero_140502870", 0x140502870ull, reimpl_zero_0_8_10);
    caso_val(N, seed, "zrdx_140a605a0", 0x140a605a0ull, reimpl_zz_rdx10);
    caso_ret(N, seed, "vtbl2r_140a8db20", 0x140a8db20ull, reimpl_vtbl2_ret<0x14115cd00ull, 0x14115cd60ull>);
    caso_ret(N, seed, "vtbl2r_140c0cc80", 0x140c0cc80ull, reimpl_vtbl2_ret<0x141180dc8ull, 0x141180de8ull>);
    caso_ret(N, seed, "vtblb_14012ced0", 0x14012ced0ull, reimpl_vtbl_byte);
    caso_ret(N, seed, "zero_140145e60", 0x140145e60ull, reimpl_zero_q3_d18);
    caso_ret(N, seed, "zero_1401464d0", 0x1401464d0ull, reimpl_zero_q4);
    caso_void(N, seed, "vazio_1402d9d50", 0x1402d9d50ull, reimpl_vazio_c);
    caso_void(N, seed, "vazio_140591270", 0x140591270ull, reimpl_vazio_c);
    caso_ret(N, seed, "zero_14082ca90", 0x14082ca90ull, reimpl_zero_8_18_d20);
    caso_ret(N, seed, "maxint_1408c74c0", 0x1408c74c0ull, reimpl_max_int);
    caso_val(N, seed, "zedx_14090dac0", 0x14090dac0ull, reimpl_zero_q3_edx);
    caso_val(N, seed, "vtblv_1409207a0", 0x1409207a0ull, reimpl_vtbl2_rdx<0x141125a18ull, 0x141125a50ull>);
    caso_val(N, seed, "vtblv_140b19310", 0x140b19310ull, reimpl_vtbl2_rdx<0x141169600ull, 0x1411696a0ull>);
    caso_ret(N, seed, "hdr8_140924530", 0x140924530ull, reimpl_hdr8_um);
    caso_ret(N, seed, "lista_140a93580", 0x140a93580ull, reimpl_lista_self);
    caso_ret(N, seed, "lista_140ada3b0", 0x140ada3b0ull, reimpl_lista_self);
    {  // 0x140ae8a70: void(obj*) — contador em +0x140; força chegar a zero
        auto o = reinterpret_cast<V1>(ar.at(0x140ae8a70ull));
        roda(
            "dec_140ae8a70", N, seed,
            [](Rng& r, char* m) {
                const u64 k = r.g() % 4;
                if (k < 3) wq(m, R0 + 0x140, k);
            },
            [&](char* m) { o(m + R0); return fecha(m); },
            [&](char* m) { reimpl_dec_zera(m + R0); return fecha(m); });
    }
    caso_ret(N, seed, "hdr8_140ed01c0", 0x140ed01c0ull, reimpl_hdr8_um);
    caso_ret(N, seed, "hdr8_140ed01f0", 0x140ed01f0ull, reimpl_hdr8_um);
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
    std::printf("\n=== F4B int lote A: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}
