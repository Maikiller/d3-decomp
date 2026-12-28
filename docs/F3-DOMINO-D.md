# F3 — Domino class D (pure functions that go through assert)

Range `0x140e40000–0x140e80000`. Files: `include/d3priv/domino_d.hpp`,
`src/portable/domino_d.cpp`, `tools/domino_d_runner.cpp`.

**Result: 28 of the 33 with 0 differences** (seeds 1, 2 and 0x5eed1234; 450 thousand cases per function).

```
cmake --build bld3b --target domino_d_runner
./bld3b/domino_d_runner D3_280_x64.exe --seed 1
```

## Runner preparation

- Runs the initializers `140109fd0..14010a100` (SIMD constants).
- Turns on the flag `14185e970`: the assert becomes a no-op. The original keeps executing after the assert,
  so the generators also use invalid inputs (out-of-range index, smaller count).
- Original and port run at the same buffer address, so written pointers compare directly.

## Ported (28)

| group | addresses |
|---|---|
| math / shapes | `e43160 e46e70 e56ce0 e57d10 e577e0 e59df0 e60fe0 e61980` |
| polytope / manifold | `e62da0 e62ee0 e63160 e634c0 e7c030 e7caf0` |
| height field / tree mesh | `e66700 e667c0 e67290 e684f0 e685b0 e68750` |
| hull builder | `e4ef20 e4fe40 e50170 e50250 e50380 e504b0 e50980 e50d10` |

## Caveats

- **`out+0x30..0x3f` of the three `ComputeMass` (`e57d10`, `e577e0`, `e60fe0`) is not compared.** The
  original writes there uninitialized stack garbage (read in the assembly: `rsp` slot never written).
  The port writes zero. The rest of the buffer is compared.
- `e50d10` only does validations by assert: in release it has no effect, and the port is an empty function.
  Its test only proves that the original does not alter memory.
- `e50980` calls `e4e9e0` (batch 3, another front). There is a `static` copy of it in `domino_d.cpp`;
  it can be replaced by the public version at integration.
- `e4ef20` was suggested as `hull_cria_faces_iniciais`, but the assembly computes a centroid of the
  mesh. The name stayed that of the recon.
- In the inputs of the hull builder, the height field and the tree mesh, the structures are synthetic,
  built from the offsets read in the assembly.

## Not ported (5)

| addr | reason |
|---|---|
| `e4dec0` | only dispatches (tail call) to the joint solvers `e69ff0 e6a630 e6d010 e70370 e73790 e75080 e776a0`; not pure without them |
| `e55470` | separation function, ~620 instructions; not ported in this pass |
| `e55dc0` | ~1030 instructions; not ported |
| `e56d60` | ~620 instructions; not ported |
| `e66a50` | `dmHeightField_slot15`, ~440 instructions; not ported |

The last four were not tested: they were left out because of size, not because of divergence.
