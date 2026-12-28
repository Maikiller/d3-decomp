// Codec front (0xa00000-0xa0ffff): port read from the assembly. See codec.hpp.
#include "d3priv/codec.hpp"

#include <cstring>
#include <initializer_list>

namespace d3priv {
namespace {

using u16 = std::uint16_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

template <class T>
T le(const void* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
template <class T>
void gr(void* p, T v) { std::memcpy(p, &v, sizeof v); }

inline u32 get(const u8* p, int o) { return (static_cast<u32>(p[o]) << 8) | p[o + 1]; }
inline void put(u8* p, int o, u32 v) { p[o] = static_cast<u8>(v >> 8); p[o + 1] = static_cast<u8>(v); }

// PCRE compile_data (only the fields used)
inline const u8* cd_fcc(const u8* cd) { return le<const u8*>(cd + 8); }
inline const u8* cd_workspace(const u8* cd) { return le<const u8*>(cd + 0x20); }
inline const u8* cd_start_code(const u8* cd) { return le<const u8*>(cd + 0x28); }
inline const u8* cd_start_pattern(const u8* cd) { return le<const u8*>(cd + 0x30); }
inline const u8* cd_hwm(const u8* cd) { return le<const u8*>(cd + 0x40); }

enum : u8 {
    OP_ALT = 0x77, OP_XCLASS = 0x70, OP_RECURSE = 0x75, OP_CALLOUT = 0x76, OP_REVERSE = 0x7c,
    OP_ASSERT = 0x7d, OP_CBRA = 0x85, OP_COND = 0x87
};

// skips all alternatives: leaves it on top of the KET
inline const u8* fim_grupo(const u8* p) {
    do p += get(p, 1);
    while (*p == OP_ALT);
    return p;
}

inline const u8* registro_ucd(const PcreTab& t, u32 c) {
    const int ic = static_cast<int>(c);
    const u32 bloco = t.ucd_stage1[ic / 128];
    const u16 r = le<u16>(t.ucd_stage2 + 2 * static_cast<std::int64_t>(static_cast<int>(bloco * 128) + ic % 128));
    return t.ucd_records + 8 * static_cast<u64>(r);
}

// a20040: ord2utf8
u32 ord2utf8(const PcreTab& t, u32 c, u8* out) {
    const i32 n = le<i32>(t.utf8_t1_size);
    i32 i = 0;
    for (; i < n; i++)
        if (static_cast<i32>(c) <= le<i32>(t.utf8_t1 + 4 * i)) break;
    u8* p = out + i;
    for (i32 j = i; j > 0; j--) {
        *p-- = static_cast<u8>(0x80 | (c & 0x3f));
        c >>= 6;
    }
    *p = static_cast<u8>(t.utf8_t2[4 * i] | c);
    return static_cast<u32>(i) + 1;
}

// decodes the UTF-8 continuation of a lead >= 0xc0; p points to the 1st following byte
u32 utf8_resto(u32 c, const u8*& p) {
    auto s = [&](int k) { return static_cast<u32>(p[k] & 0x3f); };
    if (!(c & 0x20)) { c = ((c & 0x1f) << 6) | s(0); p += 1; }
    else if (!(c & 0x10)) { c = ((c & 0x0f) << 12) | (s(0) << 6) | s(1); p += 2; }
    else if (!(c & 0x08)) { c = ((c & 0x07) << 18) | (s(0) << 12) | (s(1) << 6) | s(2); p += 3; }
    else if (!(c & 0x04)) { c = ((c & 0x03) << 24) | (s(0) << 18) | (s(1) << 12) | (s(2) << 6) | s(3); p += 4; }
    else {
        c = ((c & 0x01) << 30) | (s(0) << 24) | (s(1) << 18) | (s(2) << 12) | (s(3) << 6) | s(4);
        p += 5;
    }
    return c;
}

// common part of find_bracket / find_recurse
const u8* avanca(const PcreTab& t, const u8* code, u8 c, int utf) {
    if (c >= 0x55 && c <= 0x9b) {
        if ((c >= 0x55 && c <= 0x5a) || (c >= 0x5e && c <= 0x60)) {
            if (static_cast<u8>(code[1] - 15) <= 1) code += 2;
        } else if ((c >= 0x5b && c <= 0x5d) || c == 0x61) {
            if (static_cast<u8>(code[3] - 15) <= 1) code += 2;
        } else if (c == 0x95 || c == 0x97 || c == 0x99 || c == 0x9b) {
            code += code[1];
        }
    }
    code += t.op_len[c];
    if (utf && c >= 0x1d && c <= 0x54 && code[-1] >= 0xc0) code += t.utf8_extra[code[-1] & 0x3f];
    return code;
}

int xdig(const PcreTab& t, u8 c) { return t.ctypes[c] & 8; }
u32 hexval(u32 c) {
    if (c >= 0x61) c -= 0x20;
    return c - (c < 0x41 ? 0x30u : 0x37u);
}
bool digito(u8 c) { return c >= '0' && c <= '9'; }

}  // namespace

u8 base64_decodifica(const PcreTab& t, u8* out, u64* outlen, const u8* in, u64 n) {
    if (n & 3) return 0;
    if (*outlen < ((n + n * 2) >> 2)) return 0;
    *outlen = 0;
    while (n >= 4) {
        const u32 a = t.b64dec[in[0]];
        if (a == 0xff) return 0;
        const u32 b = t.b64dec[in[1]];
        if (b == 0xff) return 0;
        u32 acc = ((a << 6) | b) << 12;
        u8 c = in[2];
        if (c == '=') {
            if (in[3] != '=') return 0;
            out[0] = static_cast<u8>(acc >> 16);
            ++*outlen;
            return 1;
        }
        const u32 v = t.b64dec[c];
        if (v == 0xff) return 0;
        acc |= v << 6;
        const u8 d = in[3];
        if (d == '=') {
            out[0] = static_cast<u8>(acc >> 16);
            out[1] = static_cast<u8>(acc >> 8);
            *outlen += 2;
            return 1;
        }
        const u32 w = t.b64dec[d];
        if (w == 0xff) return 0;
        acc |= w;
        in += 4;
        n -= 4;
        out[0] = static_cast<u8>(acc >> 16);
        out[1] = static_cast<u8>(acc >> 8);
        out[2] = static_cast<u8>(acc);
        out += 3;
        *outlen += 3;
    }
    return 1;
}

void campo_f8_recebe_5(void* obj) { gr<u32>(static_cast<u8*>(obj) + 0xf8, 5); }

const u8* pcre_find_bracket(const PcreTab& t, const u8* code, int utf, int numero) {
    for (;;) {
        const u8 c = *code;
        if (c == 0) return nullptr;
        if (c == OP_XCLASS) code += get(code, 1);
        else if (c == OP_REVERSE) {
            if (numero < 0) return code;
            code += t.op_len[OP_REVERSE];
        } else if (c == 0x85 || c == 0x86 || c == 0x8a || c == 0x8b) {
            if (static_cast<int>(get(code, 3)) == numero) return code;
            code += t.op_len[c];
        } else {
            code = avanca(t, code, c, utf);
        }
    }
}

const u8* pcre_find_recurse(const PcreTab& t, const u8* code, int utf) {
    for (;;) {
        const u8 c = *code;
        if (c == 0) return nullptr;
        if (c == OP_RECURSE) return code;
        if (c == OP_XCLASS) code += get(code, 1);
        else code = avanca(t, code, c, utf);
    }
}

const u8* pcre_first_significant_code(const PcreTab& t, const u8* code, int pula_assert) {
    for (;;) {
        const u8 c = *code;
        if (c == 4 || c == 5) {
            if (!pula_assert) return code;
            code += t.op_len[c];
        } else if (c >= 0x7e && c <= 0x80) {
            if (!pula_assert) return code;
            code = fim_grupo(code);
            code += t.op_len[*code];
        } else if (c == OP_CALLOUT || (c >= 0x8d && c <= 0x91)) {
            code += t.op_len[c];
        } else {
            return code;
        }
    }
}

u8* pcre_auto_callout(u8* code, const u8* ptr, const u8* cd) {
    const i32 d = static_cast<i32>(static_cast<u32>(reinterpret_cast<u64>(ptr)) -
                                   static_cast<u32>(reinterpret_cast<u64>(cd_start_pattern(cd))));
    code[0] = OP_CALLOUT;
    code[1] = 0xff;
    code[2] = static_cast<u8>(d >> 8);
    code[3] = static_cast<u8>(d);
    code[4] = 0;
    code[5] = 0;
    return code + 6;
}

void pcre_complete_callout(u8* anterior, const u8* ptr, const u8* cd) {
    const u32 d = static_cast<u32>(reinterpret_cast<u64>(ptr)) - get(anterior, 2) -
                  static_cast<u32>(reinterpret_cast<u64>(cd_start_pattern(cd)));
    anterior[5] = static_cast<u8>(d);
    anterior[4] = static_cast<u8>(static_cast<i32>(d) >> 8);
}

void pcre_adjust_recurse(const PcreTab& t, u8* grupo, int ajuste, int utf, const u8* cd, u64 hwm_off) {
    u8* ptr = grupo;
    while ((ptr = const_cast<u8*>(pcre_find_recurse(t, ptr, utf))) != nullptr) {
        const u8* hc = cd_workspace(cd) + hwm_off;
        const u8* hwm = cd_hwm(cd);
        bool achou = false;
        for (; hc < hwm; hc += 2)
            if (cd_start_code(cd) + get(hc, 0) == ptr + 1) { achou = true; break; }
        if (!achou) {
            const u32 off = get(ptr, 1);
            if (cd_start_code(cd) + off >= grupo) put(ptr, 1, off + static_cast<u32>(ajuste));
        }
        ptr += 3;
    }
    for (u8* hc = const_cast<u8*>(cd_workspace(cd)) + hwm_off; hc < cd_hwm(cd); hc += 2)
        put(hc, 0, get(hc, 0) + static_cast<u32>(ajuste));
}

int pcre_get_othercase_range(const PcreTab& t, u32* cptr, u32 d, u32* ocp, u32* odp) {
    u32 c = *cptr;
    u32 outro = 0;
    for (;;) {
        if (c > d) return -1;
        const u8* r = registro_ucd(t, c);
        if (r[3] != 0) {
            *ocp = c;
            *cptr = c + 1;
            return r[3];
        }
        outro = c + le<u32>(r + 4);
        if (outro != c) break;
        c++;
    }
    *ocp = outro;
    u32 prox = outro + 1;
    for (c++; c <= d; c++) {
        const u8* r = registro_ucd(t, c);
        if (r[3] != 0 || c + le<u32>(r + 4) != prox) break;
        prox++;
    }
    *odp = prox - 1;
    *cptr = c;
    return 0;
}

u32 pcre_add_to_class(const PcreTab& t, u8* bits, u8** extra, u32 opts, const u8* cd, u32 ini, u32 fim) {
    u32 topo = fim <= 0xff ? fim : 0xff;
    u32 n8 = 0;
    auto marca = [&](u32 b) { bits[b >> 3] = static_cast<u8>(bits[b >> 3] | (1u << (b & 7))); };
    if (opts & 1) {
        if (!(opts & 0x800)) {
            if (ini <= topo) {
                n8 = topo - ini + 1;
                for (u32 c = ini; c <= topo; c++) marca(cd_fcc(cd)[c]);
            }
        } else {
            opts &= ~1u;
            u32 c = ini;
            u32 oc = fim, od = ini;  // in the original they are the argument slots themselves
            int rc;
            while ((rc = pcre_get_othercase_range(t, &c, fim, &oc, &od)) >= 0) {
                if (rc > 0) {
                    n8 += pcre_add_list_to_class(t, bits, extra, opts, cd,
                                                 reinterpret_cast<const u32*>(t.caseless) + rc, oc);
                    continue;
                }
                if (oc < ini) {
                    if (od >= ini - 1) { ini = oc; continue; }
                } else if (od <= fim) {
                    continue;
                }
                if (od <= fim || oc > fim + 1) {
                    n8 += pcre_add_to_class(t, bits, extra, opts, cd, oc, od);
                } else {
                    fim = od;
                    if (od > topo) topo = od <= 0xff ? od : 0xff;
                }
            }
        }
    }
    const bool utf = (opts & 0x800) != 0;
    if (!utf && fim > 0xff) fim = 0xff;
    for (u32 c = ini; c <= topo; c++) { marca(c); n8++; }
    if (ini <= 0xff) ini = 0x100;
    if (fim >= ini && utf) {
        u8* p = *extra;
        if (ini < fim) {
            *p++ = 2;
            p += ord2utf8(t, ini, p);
            p += ord2utf8(t, fim, p);
        } else {
            *p++ = 1;
            p += ord2utf8(t, ini, p);
        }
        *extra = p;
    }
    return n8;
}

u32 pcre_add_list_to_class(const PcreTab& t, u8* bits, u8** extra, u32 opts, const u8* cd,
                           const u32* lista, u32 exceto) {
    u32 n8 = 0;
    while (lista[0] < 0xffffffffu) {
        std::size_t n = 0;
        if (lista[0] != exceto) {
            while (lista[n + 1] == lista[0] + static_cast<u32>(n) + 1) n++;
            n8 += pcre_add_to_class(t, bits, extra, opts, cd, lista[0], lista[n]);
        }
        lista += n + 1;
    }
    return n8;
}

u32 pcre_add_not_list_to_class(const PcreTab& t, u8* bits, u8** extra, u32 opts, const u8* cd,
                               const u32* lista) {
    u32 n8 = 0;
    if (lista[0] > 0) n8 = pcre_add_to_class(t, bits, extra, opts, cd, 0, lista[0] - 1);
    while (lista[0] < 0xffffffffu) {
        while (lista[1] == lista[0] + 1) lista++;
        const u32 ate = lista[1] == 0xffffffffu ? ((opts & 0x800) ? 0x10ffffu : 0xffffffffu) : lista[1] - 1;
        n8 += pcre_add_to_class(t, bits, extra, opts, cd, lista[0] + 1, ate);
        lista++;
    }
    return n8;
}

void pcre_add_name(u8* cd, const u8* nome, int len, u32 grupo) {
    const int n = le<i32>(cd + 0x60);
    const i32 tam = le<i32>(cd + 0x64);
    u8* s = le<u8*>(cd + 0x58);
    for (int i = 0; i < n; i++) {
        int c = std::memcmp(nome, s + 2, static_cast<std::size_t>(len));
        if (c == 0 && s[2 + len] != 0) c = -1;
        if (c < 0) {
            std::memmove(s + tam, s, static_cast<std::size_t>((n - i) * tam));
            break;
        }
        s += tam;
    }
    put(s, 0, grupo);
    std::memcpy(s + 2, nome, static_cast<std::size_t>(len));
    s[2 + len] = 0;
    gr<i32>(cd + 0x60, le<i32>(cd + 0x60) + 1);
}

int pcre_check_char_prop(const PcreTab& t, u32 c, u32 ptype, u32 pdata, int negado) {
    const u8* r = registro_ucd(t, c);
    const u8 script = r[0], tipo = r[1];
    auto res = [&](bool flag) { return static_cast<int>((flag ? 1 : 0) == negado); };
    auto geral = [&]() { return le<u32>(t.gentype + 4 * tipo); };
    auto letra_num = [&]() { return ((geral() - 1) & 0xfffffffdu) == 0; };
    switch (ptype) {
        case 1: return res(static_cast<u8>(tipo - 8) <= 1 || tipo == 5);
        case 2: return res(pdata == geral());
        case 3: return res(pdata == tipo);
        case 4: return res(pdata == script);
        case 5: return res(letra_num());
        case 6:
        case 7:
            if ((c >= 9 && c <= 13) || c == 0x20 || c == 0x85 || c == 0xa0 || c == 0x1680 || c == 0x180e ||
                (c >= 0x2000 && c <= 0x200a) || c == 0x2028 || c == 0x2029 || c == 0x202f || c == 0x205f ||
                c == 0x3000)
                return negado;
            return res(geral() == 6);
        case 8: return res(letra_num() || c == 0x5f);
        case 9: {
            const u8* p = t.caseless + 4 * r[3];
            for (;; p += 4) {
                if (c < le<u32>(p)) return negado == 0;
                if (c == le<u32>(p)) return negado;
            }
        }
        default: return 0;
    }
}

int pcre_check_posix_syntax(const u8* ptr, const u8** fim) {
    const u8 term = ptr[1];
    ptr += 2;
    while (*ptr != 0) {
        if (*ptr == '\\' && (ptr[1] == ']' || ptr[1] == '\\')) {
            ptr++;
        } else {
            const u8 d = *ptr;
            if ((d == '[' && ptr[1] == term) || d == ']') return 0;
            if (d == term && ptr[1] == ']') {
                *fim = ptr;
                return 1;
            }
        }
        ptr++;
    }
    return 0;
}

int pcre_could_be_empty_branch(const PcreTab& t, const u8* code, const u8* fim, int utf, const u8* cd,
                               const void* recursoes) {
    struct Rec { const void* ant; const u8* grupo; };
    code = pcre_first_significant_code(t, code + t.op_len[*code], 1);
    while (code < fim) {
        u8 c = *code;
        if (c == OP_ASSERT) {
            code = fim_grupo(code);
            c = *code;
        } else if (c == OP_RECURSE) {
            const u8* scode = cd_start_code(cd) + get(code, 1);
            const u8* ws = cd_workspace(cd);
            if (ws != nullptr) {
                const u32 alvo = static_cast<u32>(code - cd_start_code(cd)) + 1;
                for (const u8* hwm = cd_hwm(cd); ws < hwm; ws += 2)
                    if (get(ws, 0) == alvo) return 1;
                if (get(scode, 1) == 0) return 1;
            }
            const u8* fg = fim_grupo(scode);
            if (!(code >= scode && code <= fg)) {
                const void* r = recursoes;
                while (r != nullptr && le<const u8*>(static_cast<const u8*>(r) + 8) != scode)
                    r = le<const void*>(r);
                if (r == nullptr) {
                    const Rec este{recursoes, scode};
                    bool vazio = false;
                    do {
                        if (pcre_could_be_empty_branch(t, scode, fim, utf, cd, &este)) { vazio = true; break; }
                        scode += get(scode, 1);
                    } while (*scode == OP_ALT);
                    if (!vazio) return 0;
                }
            }
        } else if ((c >= 0x92 && c <= 0x94) || c == 0xa1) {
            code += t.op_len[c];
            code = fim_grupo(code);
            c = *code;
        } else if (c >= 0x88 && c <= 0x8b) {
            code = fim_grupo(code);
            c = *code;
        } else if ((c >= 0x81 && c <= 0x87) || c == 0x8c) {
            if (get(code, 1) == 0) return 1;
            if (c == OP_COND && code[get(code, 1)] != OP_ALT) {
                code += get(code, 1);
                c = *code;
            } else {
                bool vazio = false;
                do {
                    if (!vazio && pcre_could_be_empty_branch(t, code, fim, utf, cd, recursoes)) vazio = true;
                    code += get(code, 1);
                } while (*code == OP_ALT);
                if (!vazio) return 0;
                c = *code;
            }
        } else if (c >= 6 && c <= 0x9b) {
            // table a0cae8/a0cac0
            auto em = [c](std::initializer_list<u8> l) {
                for (u8 v : l)
                    if (v == c) return true;
                return false;
            };
            if ((c >= 6 && c <= 0x16) || (c >= 0x1d && c <= 0x20) || em({0x23, 0x24, 0x29, 0x2b, 0x30, 0x31,
                    0x36, 0x38, 0x3d, 0x3e, 0x43, 0x45, 0x4a, 0x4b, 0x50, 0x52, 0x57, 0x58, 0x5d, 0x5f})) {
                return 0;
            }
            if (em({0x6e, 0x6f, 0x70})) {
                const u8* p;
                if (c == 0x70) {
                    code += get(code, 1);
                    p = code;
                    // in the original the offset is added to both pointers
                } else {
                    p = code + t.op_len[0x6e];
                }
                const u8 rep = *p;
                if (rep < 0x62 || rep > 0x6d) return 0;
                if (rep == 0x64 || rep == 0x65 || rep == 0x6b) return 0;
                if ((rep == 0x68 || rep == 0x69 || rep == 0x6d) && get(p, 1) > 0) return 0;
            } else if (em({0x21, 0x22, 0x25, 0x26, 0x2a, 0x2c, 0x2e, 0x2f, 0x32, 0x33, 0x37, 0x39, 0x3b, 0x3c,
                           0x3f, 0x40, 0x44, 0x46, 0x48, 0x49, 0x4c, 0x4d, 0x51, 0x53})) {
                if (utf && code[1] >= 0xc0) code += t.utf8_extra[code[1] & 0x3f];
            } else if (em({0x27, 0x28, 0x2d, 0x34, 0x35, 0x3a, 0x41, 0x42, 0x47, 0x4e, 0x4f, 0x54})) {
                if (utf && code[3] >= 0xc0) code += t.utf8_extra[code[3] & 0x3f];
            } else if (em({0x55, 0x56, 0x59, 0x5a, 0x5e, 0x60})) {
                if (static_cast<u8>(code[1] - 15) <= 1) code += 2;
            } else if (em({0x5b, 0x5c, 0x61})) {
                if (static_cast<u8>(code[3] - 15) <= 1) code += 2;
            } else if (c >= 0x77 && c <= 0x7b) {
                return 1;
            } else if (em({0x95, 0x97, 0x99, 0x9b})) {
                code += code[1];
            }
        }
        code = pcre_first_significant_code(t, code + t.op_len[c], 1);
    }
    return 1;
}

int pcre_could_be_empty(const PcreTab& t, const u8* code, const u8* fim, const void* bc, int utf,
                        const u8* cd) {
    while (bc != nullptr) {
        const u8* atual = le<const u8*>(static_cast<const u8*>(bc) + 8);
        if (atual < code) break;
        if (!pcre_could_be_empty_branch(t, atual, fim, utf, cd, nullptr)) return 0;
        bc = le<const void*>(bc);
    }
    return 1;
}

const char* pcre_find_error_text(const PcreTab& t, int n) {
    const char* s = t.erros;
    for (; n > 0; n--) {
        while (*s++ != 0) {}
        if (*s == 0) return t.erro_ausente;
    }
    return s;
}

u32 pcre_find_firstassertedchar(const PcreTab& t, const u8* code, int* flags, int em_assert) {
    i32 cf = -1;
    u32 c = 0;
    *flags = cf;
    do {
        const u8 op0 = *code;
        const int off = (op0 == 0x85 || op0 == 0x8a || op0 == 0x86 || op0 == 0x8b) ? 5 : 3;
        const u8* s = pcre_first_significant_code(t, code + off, 1);
        const u8 op = *s;
        if (op == OP_ASSERT || (op >= 0x81 && op <= 0x86) || op == 0x8a || op == 0x8b) {
            int df;
            const u32 d = pcre_find_firstassertedchar(t, s, &df, op == OP_ASSERT);
            if (df < 0) return 0;
            if (cf < 0) { c = d; cf = df; }
            else if (c != d || cf != df) return 0;
        } else {
            bool sensivel;
            if (op == 0x29) { s += 2; sensivel = true; }
            else if (op == 0x1d || op == 0x23 || op == 0x24 || op == 0x2b) sensivel = true;
            else if (op == 0x36) { s += 2; sensivel = false; }
            else if (op == 0x1e || op == 0x30 || op == 0x31 || op == 0x38) sensivel = false;
            else return 0;
            if (!em_assert) return 0;
            const u32 v = s[1];
            if (cf < 0) { cf = sensivel ? 0 : 1; c = v; }
            else if (c != v) return 0;
        }
        code += get(code, 1);
    } while (*code == OP_ALT);
    *flags = cf;
    return c;
}

int pcre_find_minlength(const PcreTab& t, const u8* code, int utf, int permite_recurse, const u8* cd,
                        const void* recursoes) {
    struct Rec { const void* ant; const u8* grupo; };
    const u8* cc = code + 3;
    int ramo = 0, comp = -1;
    auto extra_utf = [&]() {
        if (utf && cc[-1] >= 0xc0) cc += t.utf8_extra[cc[-1] & 0x3f];
    };
    for (;;) {
        const u8 op = *cc;
        if (op > 0xa1) return -4;
        if (op == 0 || (op >= 0x77 && op <= 0x78) || op == 0x9e || op == 0x9f) {
            if (comp < 0) comp = ramo;
            else if (comp != ramo) return -1;
            if (*cc != OP_ALT) return comp;
            cc += 3;
            ramo = 0;
        } else if ((op >= 1 && op <= 5) || (op >= 0x17 && op <= 0x1c) || op == 0x76 || op == 0x7c ||
                   (op >= 0x8d && op <= 0x91) || op == 0x96 || op == 0x98 || op == 0x9a || op == 0x9c ||
                   op == 0x9d || op == 0xa0) {
            cc += t.op_len[op];
        } else if ((op >= 6 && op <= 0x0d) || (op >= 0x12 && op <= 0x15)) {
            ramo++;
            cc++;
        } else if (op == 0x0f || op == 0x10) {
            cc += 3;
            ramo++;
        } else if (op == 0x0e) {
            return -2;
        } else if (op >= 0x1d && op <= 0x20) {
            ramo++;
            cc += 2;
            extra_utf();
        } else if (op == 0x29 || op == 0x36 || op == 0x43 || op == 0x50) {
            ramo += static_cast<int>(get(cc, 1));
            cc += 4;
            extra_utf();
        } else if (op == 0x5d) {
            const int n = static_cast<int>(get(cc, 1));
            if (static_cast<u8>(cc[3] - 15) <= 1) cc += 2;
            ramo += n;
            cc += 4;
        } else if (op >= 0x6e && op <= 0x70) {
            cc += op == 0x70 ? get(cc, 1) : t.op_len[0x6e];
            const u8 rep = *cc;
            if (rep < 0x62 || rep > 0x6d) {
                ramo++;
            } else {
                if (!(rep == 0x68 || rep == 0x69 || rep == 0x6d)) return -1;
                const u32 a = get(cc, 1), b = get(cc, 3);
                if (a != b) return -1;
                ramo += static_cast<int>(a);
                cc += 5;
            }
        } else if (op >= 0x62 && op <= 0x6d) {
            return -4;
        } else if (op == OP_RECURSE) {
            if (!permite_recurse) return -3;
            const u8* cs = cd_start_code(cd) + get(cc, 1);
            const u8* ce = fim_grupo(cs);
            if (cc > cs && cc < ce) return -1;
            const void* r = recursoes;
            for (; r != nullptr; r = le<const void*>(r))
                if (le<const u8*>(static_cast<const u8*>(r) + 8) == cs) return -1;
            const Rec este{recursoes, cs};
            const int d = pcre_find_minlength(t, cs + 2, utf, permite_recurse, cd, &este);
            if (d < 0) return d;
            ramo += d;
            cc += 3;
        } else if (op >= 0x7d && op <= 0x80) {
            cc = fim_grupo(cc) + 3;
        } else if (op == 0x81 || op == 0x82 || op == 0x83 || op == 0x85 || op == 0x87) {
            const int d = pcre_find_minlength(t, cc + (op == OP_CBRA ? 2 : 0), utf, permite_recurse, cd,
                                              recursoes);
            if (d < 0) return d;
            ramo += d;
            cc = fim_grupo(cc) + 3;
        } else if (op == 0x95 || op == 0x97 || op == 0x99 || op == 0x9b) {
            cc += cc[1] + t.op_len[op];
        } else {
            return -1;
        }
    }
}

u8 pcre_get_repeat_base(u8 c) {
    if (c > 0x61) return c;
    if (c >= 0x55) return 0x55;
    if (c >= 0x48) return 0x48;
    if (c >= 0x3b) return 0x3b;
    return c >= 0x2e ? 0x2e : 0x21;
}

const u8* pcre_get_chr_property_list(const PcreTab& t, const u8* code, int utf, const u8* fcc, u32* lista) {
    u8 c = code[0];
    const u8* p = code + 1;
    lista[0] = c;
    lista[1] = 0;
    if (static_cast<u8>(c - 0x21) <= 0x40) {
        const u8 base = pcre_get_repeat_base(c);
        c = static_cast<u8>(c - base);
        if (static_cast<u8>(c - 6) <= 2 || c == 12) p += 2;
        lista[1] = (c <= 10 && ((0x50cu >> c) & 1)) ? 0 : 1;
        if (base == 0x21) lista[0] = 0x1d;
        else if (base == 0x2e) lista[0] = 0x1e;
        else if (base == 0x3b) lista[0] = 0x1f;
        else if (base == 0x48) lista[0] = 0x20;
        else if (base == 0x55) lista[0] = *p++;
        c = static_cast<u8>(lista[0]);
    }
    if ((c >= 6 && c <= 0x0d) || (c >= 0x11 && c <= 0x1a)) return p;
    if (c == 0x0f || c == 0x10) {
        if (p[0] != 9) {
            lista[2] = p[0];
            lista[3] = p[1];
            return p + 2;
        }
        const u8* s = t.caseless + 4 * p[1];
        u32* d = lista + 2;
        while (d < lista + 8) {
            const u32 v = le<u32>(s);
            *d++ = v;
            s += 4;
            if (v == 0xffffffffu) {
                lista[0] = c == 0x10 ? 0x1d : 0x1f;
                return p + 2;
            }
        }
        lista[2] = p[2];
        lista[3] = p[3];
        return p + 2;
    }
    if (c == 0x1d || c == 0x1f) {
        u32 v = *p++;
        if (utf && v >= 0xc0) v = utf8_resto(v, p);
        lista[2] = v;
        lista[3] = 0xffffffffu;
        return p;
    }
    if (c == 0x1e || c == 0x20) {
        lista[0] = c == 0x1e ? 0x1d : 0x1f;
        u32 v = *p++;
        if (utf && v >= 0xc0) v = utf8_resto(v, p);
        lista[2] = v;
        u32 o;
        if (v >= 0x80 && (v >= 0x100 || utf)) o = v + le<u32>(registro_ucd(t, v) + 4);
        else o = fcc[v];
        lista[3] = o;
        if (v == o) lista[3] = 0xffffffffu;
        else lista[4] = 0xffffffffu;
        return p;
    }
    if (c >= 0x6e && c <= 0x70) {
        const u8* e = c == 0x70 ? p + get(p, 0) - 1 : p + 32;
        const u8 rep = *e;
        if (rep >= 0x62 && rep <= 0x6d) {
            if (rep == 0x68 || rep == 0x69 || rep == 0x6d) {
                lista[1] = get(e, 1) == 0;
                e += 5;
            } else if (rep == 0x64 || rep == 0x65 || rep == 0x6b) {
                e++;
            } else {
                lista[1] = 1;
                e++;
            }
        }
        lista[2] = static_cast<u32>(e - p);
        return e;
    }
    return nullptr;
}

int pcre_get_ucp(const PcreTab& t, const u8** ptrptr, int* neg, u32* ptype, u32* pdata, int* errptr) {
    const u8* p = *ptrptr + 1;
    char nome[32];
    auto mal = [&]() {
        *errptr = 0x2e;
        *ptrptr = p;
        return 0;
    };
    const u8 c = *p;
    if (c == 0) return mal();
    *neg = 0;
    if (c == '{') {
        if (p[1] == '^') {
            *neg = 1;
            p++;
        }
        int i = 0;
        for (;;) {
            const u8 d = *++p;
            if (d == 0) return mal();
            if (d == '}') break;
            nome[i++] = static_cast<char>(d);
            if (i >= 0x1f) return mal();
        }
        nome[i] = 0;
    } else {
        nome[0] = static_cast<char>(c);
        nome[1] = 0;
    }
    *ptrptr = p;
    int lo = 0, hi = le<i32>(t.utt_size);
    while (lo < hi) {
        const int m = (lo + hi) >> 1;
        const u8* e = t.utt + 6 * m;
        const int r = std::strcmp(nome, reinterpret_cast<const char*>(t.utt_names + le<u16>(e)));
        if (r == 0) {
            *ptype = le<u16>(e + 2);
            *pdata = le<u16>(e + 4);
            return 1;
        }
        if (r > 0) lo = m + 1;
        else hi = m;
    }
    *errptr = 0x2f;
    *ptrptr = p;
    return 0;
}

int pcre_is_anchored(const PcreTab& t, const u8* code, u32 mapa, const u8* cd, int atomicos) {
    do {
        const u8* s = pcre_first_significant_code(t, code + t.op_len[*code], 0);
        const u8 op = *s;
        if (op == 0x83 || op == 0x84 || op == 0x88 || op == 0x89 || op == OP_ASSERT || op == OP_COND) {
            if (!pcre_is_anchored(t, s, mapa, cd, atomicos)) return 0;
        } else if (op == 0x85 || op == 0x86 || op == 0x8a || op == 0x8b) {
            const u32 n = get(s, 3);
            const u32 m = mapa | (n < 32 ? 1u << n : 1u);
            if (!pcre_is_anchored(t, s, m, cd, atomicos)) return 0;
        } else if (op == 0x81 || op == 0x82) {
            if (!pcre_is_anchored(t, s, mapa, cd, atomicos + 1)) return 0;
        } else if (op == 0x55 || op == 0x56 || op == 0x5e) {
            if (s[1] != 0x0d || (le<u32>(cd + 0x80) & mapa) || atomicos > 0 || le<i32>(cd + 0xa0) != 0) return 0;
        } else if (!(op == 1 || op == 2 || op == 0x1b)) {
            return 0;
        }
        code += get(code, 1);
    } while (*code == OP_ALT);
    return 1;
}

int pcre_is_startline(const PcreTab& t, const u8* code, u32 mapa, const u8* cd, int atomicos, int em_assert) {
    do {
        const u8* s = pcre_first_significant_code(t, code + t.op_len[*code], 0);
        u8 op = *s;
        if (op == OP_COND) {
            s += 3;
            u8 a = *s;
            if (a == OP_CALLOUT) {
                s += t.op_len[OP_CALLOUT];
                a = *s;
            }
            if ((a >= 0x8d && a <= 0x91) || a == 0x9d) return 0;
            if (!pcre_is_startline(t, s, mapa, cd, atomicos, 1)) return 0;
            s = pcre_first_significant_code(t, fim_grupo(s) + 3, 0);
            op = *s;
        }
        if (op == 0x83 || op == 0x84 || op == 0x88 || op == 0x89) {
            if (!pcre_is_startline(t, s, mapa, cd, atomicos, em_assert)) return 0;
        } else if (op == 0x85 || op == 0x86 || op == 0x8a || op == 0x8b) {
            const u32 n = get(s, 3);
            const u32 m = mapa | (n < 32 ? 1u << n : 1u);
            if (!pcre_is_startline(t, s, m, cd, atomicos, em_assert)) return 0;
        } else if (op == OP_ASSERT) {
            if (!pcre_is_startline(t, s, mapa, cd, atomicos, 1)) return 0;
        } else if (op == 0x81 || op == 0x82) {
            if (!pcre_is_startline(t, s, mapa, cd, atomicos + 1, em_assert)) return 0;
        } else if (op == 0x55 || op == 0x56 || op == 0x5e) {
            if (s[1] != 0x0c || (le<u32>(cd + 0x80) & mapa) || atomicos > 0 || le<i32>(cd + 0xa0) != 0 ||
                em_assert)
                return 0;
        } else if (!(op == 0x1b || op == 0x1c)) {
            return 0;
        }
        code += get(code, 1);
    } while (*code == OP_ALT);
    return 1;
}

int pcre_is_counted_repeat(const u8* p) {
    if (!digito(*p)) return 0;
    p++;
    while (digito(*p)) p++;
    if (*p == '}') return 1;
    if (*p != ',') return 0;
    if (p[1] == '}') return 1;
    if (!digito(p[1])) return 0;
    p += 2;
    while (digito(*p)) p++;
    return *p == '}';
}

const u8* pcre_read_repeat_counts(const u8* p, int* minp, int* maxp, int* errptr) {
    int mn = 0, mx = -1;
    while (digito(*p)) {
        mn = mn * 10 + (*p++ - '0');
        if (mn > 0xffff) {
            *errptr = 5;
            return p;
        }
    }
    if (*p == '}') {
        mx = mn;
    } else if (*++p != '}') {
        mx = 0;
        while (digito(*p)) {
            mx = mx * 10 + (*p++ - '0');
            if (mx > 0xffff) {
                *errptr = 5;
                return p;
            }
        }
        if (mx < mn) {
            *errptr = 4;
            return p;
        }
    }
    *minp = mn;
    *maxp = mx;
    return p;
}

int pcre_check_escape(const PcreTab& t, const u8** ptrptr, u32* chptr, int* errptr, int bracount, u32 opts,
                      int isclass) {
    const u8* ptr = *ptrptr;
    u32 c = ptr[1];
    ptr += 2;
    int esc = 0;
    const bool utf = (opts & 0x800) != 0, js = (opts & 0x2000000) != 0;
    if (utf && c >= 0xc0) c = utf8_resto(c, ptr);
    const u8* seg = ptr;  // byte following the character
    ptr--;
    const u8* orig = ptr;
    auto surrogate = [&]() {
        if (utf && c - 0xd800 <= 0x7ff) *errptr = 0x49;
    };
    auto numero_grande = [&](u8 atual, const u8* anterior) {
        ptr = anterior;
        if (digito(atual)) {
            u8 a;
            do {
                a = ptr[2];
                ptr++;
            } while (digito(a));
        }
        *errptr = 0x3d;
    };
    auto octal = [&]() {
        int n = 0;
        ptr = orig;
        c -= 0x30;
        do {
            const u8 d = ptr[1];
            n++;
            if (static_cast<u8>(d - '0') > 7) break;
            c = d + (c - 6) * 8;
            ptr++;
        } while (n < 2);
        if (!utf && c > 0xff) *errptr = 0x33;
    };

    do {
        if (c == 0) {
            *errptr = 1;
            break;
        }
        const u32 k = c - 0x30;
        if (k > 0x4a) break;
        const int tab = le<std::int16_t>(t.escapes + 2 * k);
        if (tab != 0) {
            if (tab > 0) c = static_cast<u32>(tab);
            else esc = -tab;
        } else if (k == 0) {
            octal();
            break;
        } else if (c >= '1' && c <= '9') {
            bool octal_depois = true;
            if (isclass == 0) {
                i32 n = static_cast<i32>(k);
                u8 d = *seg;
                bool estourou = false;
                while (digito(d)) {
                    const u8* anterior = ptr;
                    ptr++;
                    if (n > 0xccccccb) {
                        numero_grande(*ptr, anterior);
                        estourou = true;
                        break;
                    }
                    n = n * 10 + d - '0';
                    d = ptr[1];
                }
                if (estourou) break;
                if (n < 8 || n <= bracount) {
                    esc = -n;
                    octal_depois = false;
                }
            }
            if (octal_depois) {
                c = *orig;
                ptr = orig;
                if (c < 0x38) octal();
                break;
            }
        } else if (c == 'L' || c == 'l') {
            *errptr = 0x25;
            break;
        } else if (c == 'U') {
            if (!js) *errptr = 0x25;
            break;
        } else if (c == 'c') {
            c = *seg;
            ptr = seg;
            if (c == 0) *errptr = 2;
            else if (c > 0x7f) *errptr = 0x44;
            else {
                if (c >= 'a' && c <= 'z') c -= 32;
                c ^= 0x40;
            }
            break;
        } else if (c == 'g') {
            if (isclass != 0) break;
            const u8 d = *seg;
            if (d == '<' || d == '\'') {
                esc = 0x1b;
                break;
            }
            bool chaves = false;
            if (d == '{') {
                const u8* p = ptr + 2;
                while (*p != 0 && *p != '}' && (*p == '-' || digito(*p))) p++;
                if (*p != 0 && *p != '}') {
                    esc = 0x1c;
                    break;
                }
                chaves = true;
                ptr = seg;
            }
            const u8 sinal = ptr[1];
            if (sinal == '-') ptr++;
            i32 n = 0;
            u8 e = ptr[1];
            bool estourou = false;
            while (digito(e)) {
                const u8* anterior = ptr;
                ptr++;
                if (n > 0xccccccb) {
                    numero_grande(*ptr, anterior);
                    estourou = true;
                    break;
                }
                n = n * 10 + e - '0';
                e = ptr[1];
            }
            if (estourou) break;
            if (chaves) {
                ptr++;
                if (*ptr != '}') {
                    *errptr = 0x39;
                    break;
                }
            }
            if (n == 0) {
                *errptr = 0x3a;
                break;
            }
            if (sinal == '-') {
                if (n > bracount) {
                    *errptr = 0xf;
                    break;
                }
                n = bracount - n + 1;
            }
            esc = -n;
        } else if (c == 'o') {
            if (*seg != '{') {
                *errptr = 0x51;
                break;
            }
            if (ptr[2] == '}') {
                *errptr = 0x56;
                break;
            }
            ptr += 2;
            c = 0;
            u8 d = *ptr;
            bool estourou = false, sem_fim = false;
            while (d >= '0' && d <= '7') {
                const u32 v = *ptr++;
                if (!(c == 0 && v == '0')) {
                    c = v - '0' + c * 8;
                    if (c > (utf ? 0x10ffffu : 0xffu)) {
                        estourou = true;
                        break;
                    }
                }
                d = *ptr;
                if (d < '0') {
                    sem_fim = true;
                    break;
                }
            }
            if (estourou) {
                // a065e0: advances over the remaining octal digits
                u8 a = *ptr;
                while (a >= '0' && a <= '7') a = *++ptr;
                *errptr = 0x22;
            } else if (sem_fim || *ptr != '}') {
                *errptr = 0x50;
            } else {
                surrogate();
            }
            break;
        } else if (c == 'u') {
            if (!js) {
                *errptr = 0x25;
                break;
            }
            if (!xdig(t, seg[0]) || !xdig(t, ptr[2]) || !xdig(t, ptr[3]) || !xdig(t, ptr[4])) break;
            c = (((((hexval(seg[0]) << 4) + hexval(ptr[2])) << 4) + hexval(ptr[3])) << 4) + hexval(ptr[4]);
            ptr += 4;
            if (c <= (utf ? 0x10ffffu : 0xffu)) surrogate();
            else *errptr = 0x4c;
            break;
        } else if (c == 'x') {
            const u8 d = *seg;
            if (js) {
                if (!xdig(t, d) || !xdig(t, ptr[2])) break;
                c = (hexval(d) << 4) + hexval(ptr[2]);
                ptr += 2;
            } else if (d == '{') {
                u8 h = ptr[2];
                ptr += 2;
                if (h == '}') {
                    *errptr = 0x56;
                    break;
                }
                c = 0;
                if (!xdig(t, h)) {
                    *errptr = 0x4f;
                    break;
                }
                bool estourou = false;
                for (;;) {
                    ptr++;
                    if (!(c == 0 && h == '0')) {
                        c = (c << 4) + hexval(h);
                        if (c > (utf ? 0x10ffffu : 0xffu)) {
                            estourou = true;
                            break;
                        }
                    }
                    h = *ptr;
                    if (!xdig(t, h)) break;
                }
                if (estourou) {
                    if (xdig(t, *ptr))
                        while (xdig(t, *++ptr)) {}
                    *errptr = 0x22;
                } else if (h == '}') {
                    surrogate();
                } else {
                    *errptr = 0x4f;
                }
            } else {
                c = 0;
                int n = 0;
                do {
                    const u8 h = ptr[1];
                    n++;
                    if (!xdig(t, h)) break;
                    ptr++;
                    c = (c << 4) + hexval(h);
                } while (n < 2);
            }
            break;
        } else {
            if (opts & 0x40) *errptr = 3;
            break;
        }
        // a064a0: \N{ is only valid if it is a quantifier
        if (esc == 0x0c && ptr[1] == '{' && !pcre_is_counted_repeat(ptr + 2)) *errptr = 0x25;
    } while (false);

    if ((opts & 0x20000000) && static_cast<u32>(esc - 6) <= 5) esc += 0x17;
    *ptrptr = ptr;
    *chptr = c;
    return esc;
}

}  // namespace d3priv
