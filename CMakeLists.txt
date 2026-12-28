cmake_minimum_required(VERSION 3.20)
project(d3priv C CXX)  # C para os .c do MinHook

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Runtime estático: a pasta do jogo traz a msvcp140.dll 14.0.23918 (2015), e o
# std::mutex do MSVC 2022 não é compatível com ela (falha no primeiro lock).
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Núcleo portável: sem Windows, compila em qualquer host (base dos testes e das
# funções decompiladas puras). O lado Windows da DLL (dllmain, exports, hooks) é
# adicionado só no MSVC, numa etapa seguinte.
add_library(d3priv_portable STATIC
    src/portable/crc32.cpp
    src/portable/sha256.cpp
    src/portable/ini.cpp
    src/portable/registry.cpp
    src/portable/report.cpp
    src/portable/hash_nome.cpp
    src/portable/math_anim.cpp
    src/portable/bits.cpp
    src/portable/attr.cpp
    src/portable/mov_a.cpp
    src/portable/mov_b.cpp
    src/portable/anim_a.cpp
    src/portable/anim_b.cpp
    src/portable/anim_c.cpp
    src/portable/col_a.cpp
    src/portable/col_b.cpp
    src/portable/rnd_a.cpp
    src/portable/rnd_b.cpp
    src/portable/txt_a.cpp
    src/portable/txt_b.cpp
    src/portable/txt_c.cpp
    src/portable/txt_d.cpp
    src/portable/util_a.cpp
    src/portable/util_b.cpp
    src/portable/netmsg.cpp
    src/portable/netdesc.cpp
    src/portable/netmotor.cpp
    src/portable/online_svc.cpp
    src/portable/nethandlers.cpp
    src/portable/geom.cpp
    src/portable/nav_a.cpp
    src/portable/nav_b.cpp
    src/portable/codec.cpp
    src/portable/fmt_a.cpp
    src/portable/mini.cpp
    src/portable/domino.cpp
    src/portable/domino_b.cpp
    src/portable/domino_c.cpp
    src/portable/domino_d.cpp
    src/portable/pano_a.cpp
    src/portable/fita_a.cpp
    src/portable/cor_a.cpp
    src/portable/ui_a.cpp
    src/portable/trace_writer.cpp
    src/portable/f4.cpp
    src/portable/f4_float.cpp
    src/portable/f4_int_med.cpp)
target_include_directories(d3priv_portable PUBLIC include)

# Matemática fiel: sem contração em FMA e arredondamento preciso. Vale p/ a lib
# toda (crc/sha/hash não contêm FP que mude).
if(MSVC)
    target_compile_options(d3priv_portable PRIVATE /fp:precise)
else()
    target_compile_options(d3priv_portable PRIVATE -ffp-contract=off -fno-math-errno)
endif()

# A DLL (version.dll) só compila no MSVC x64 (ABI de C++ + MinHook + Win32).
if(WIN32)
    enable_language(ASM_MASM)
    add_library(version SHARED
        src/win/dllmain.cpp
        src/win/runtime.cpp
        src/win/forwarders.cpp
        src/win/forwarders.asm
        src/win/thunks.asm
        src/win/generated/thunks.asm
        src/win/hook_engine.cpp
        src/win/guard.cpp
        src/win/functions.cpp
        src/win/trace_capture.cpp
        src/win/seq_capture.cpp
        src/win/seq_capture_grav.cpp
        src/win/obj_capture.cpp
        src/win/hdlr_capture.cpp
        src/win/vendor/minhook/src/buffer.c
        src/win/vendor/minhook/src/hook.c
        src/win/vendor/minhook/src/trampoline.c
        src/win/vendor/minhook/src/hde/hde32.c
        src/win/vendor/minhook/src/hde/hde64.c)
    target_link_libraries(version PRIVATE d3priv_portable ws2_32)
    target_include_directories(version PRIVATE src/win src/win/vendor/minhook/include)
    target_compile_definitions(version PRIVATE UNICODE _UNICODE)
    set_target_properties(version PROPERTIES OUTPUT_NAME "version" PREFIX "")
    target_link_options(version PRIVATE "/DEF:${CMAKE_SOURCE_DIR}/src/win/exports.def")
    # thunks (manual e gerado) usam INCLUDE thunk_macro.inc -> precisam do /I.
    set_source_files_properties(src/win/thunks.asm src/win/generated/thunks.asm PROPERTIES
        COMPILE_FLAGS "/I\"${CMAKE_SOURCE_DIR}/src/win\"")
endif()

enable_testing()

add_executable(crc32_test tests/crc32_test.cpp)
target_link_libraries(crc32_test PRIVATE d3priv_portable)
add_test(NAME crc32 COMMAND crc32_test)

add_executable(portable_test tests/portable_test.cpp)
target_link_libraries(portable_test PRIVATE d3priv_portable)
add_test(NAME portable COMMAND portable_test)

add_executable(registry_test tests/registry_test.cpp)
target_link_libraries(registry_test PRIVATE d3priv_portable)
add_test(NAME registry COMMAND registry_test)

add_executable(hash_test tests/hash_test.cpp)
target_link_libraries(hash_test PRIVATE d3priv_portable)
add_test(NAME hash COMMAND hash_test)

# Teste de host do DETOUR GERADO, com funções inventadas (tests/gen/funcoes_teste.lista):
# prova que o gerador serve para funções NOVAS (nulo, sobreposição, saída >4 KiB,
# saída parcial sem falso positivo) e que ACUSA diferença real. Roda no Linux.
add_executable(gen_detour_test tests/gen/gen_detour_test.cpp)
target_link_libraries(gen_detour_test PRIVATE d3priv_portable)
target_include_directories(gen_detour_test PRIVATE tests/generated)
add_test(NAME gen_detour COMMAND gen_detour_test)

# Auto-teste do thunk (só MSVC/MASM): prova que o thunk de produção preserva os
# voláteis ao redor de um detour que suja tudo.
if(WIN32)
    add_executable(thunk_test tests/win/thunk_test.cpp tests/win/thunk_selftest.asm)
    set_source_files_properties(tests/win/thunk_selftest.asm PROPERTIES
        COMPILE_FLAGS "/I\"${CMAKE_SOURCE_DIR}/src/win\"")
    add_test(NAME thunk COMMAND thunk_test)
endif()

# CLIs usados pelos testes diferenciais contra as funções reais.
add_executable(crc_cli tests/crc_cli.cpp)
target_link_libraries(crc_cli PRIVATE d3priv_portable)
add_executable(hash_cli tests/hash_cli.cpp)
target_link_libraries(hash_cli PRIVATE d3priv_portable)
add_executable(math_cli tests/math_cli.cpp)
target_link_libraries(math_cli PRIVATE d3priv_portable)

# Runner nativo: chama as originais do exe mapeado em memória (ms_abi + mmap, só
# Linux x86-64). Só compila aqui; rodar exige o exe (ver tools/orig_runner.cpp).
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
    add_executable(orig_runner tools/orig_runner.cpp)
    target_link_libraries(orig_runner PRIVATE d3priv_portable)
    target_include_directories(orig_runner PRIVATE ${CMAKE_SOURCE_DIR})
    target_compile_options(orig_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3b: GetMessageInfo (opcode -> tipo/tamanho/nome) contra a original. Rodar exige o exe.
    add_executable(msginfo_runner tools/msginfo_runner.cpp)
    target_link_libraries(msginfo_runner PRIVATE d3priv_portable)
    target_compile_options(msginfo_runner PRIVATE -O2)

    # Fase 3b (lado offline do captura-e-reproduz): traço sintético com a original -> replay na nossa.
    # Só o trace_synth precisa do exe; o replay_runner lê o arquivo de traço.
    add_executable(trace_synth tools/trace_synth.cpp)
    target_link_libraries(trace_synth PRIVATE d3priv_portable)
    target_compile_options(trace_synth PRIVATE -O2)

    add_executable(replay_runner tools/replay_runner.cpp)
    target_link_libraries(replay_runner PRIVATE d3priv_portable)
    target_compile_options(replay_runner PRIVATE -O2)

    add_executable(seq_synth tools/seq_synth.cpp)
    target_link_libraries(seq_synth PRIVATE d3priv_portable)
    target_compile_options(seq_synth PRIVATE -O2)

    add_executable(seq_replay tools/seq_replay.cpp)
    target_link_libraries(seq_replay PRIVATE d3priv_portable)
    target_compile_options(seq_replay PRIVATE -O2)

    add_executable(seq_synth_grav tools/seq_synth_grav.cpp)
    target_link_libraries(seq_synth_grav PRIVATE d3priv_portable)
    target_compile_options(seq_synth_grav PRIVATE -O2)

    add_executable(seq_replay_grav tools/seq_replay_grav.cpp)
    target_link_libraries(seq_replay_grav PRIVATE d3priv_portable)
    target_compile_options(seq_replay_grav PRIVATE -O2)

    # Runner do lote 1 da Fase 2 (primitivas de leitura de bits): valida as 11
    # funcoes contra as originais via BitStream + vtable real. Rodar exige o exe.
    add_executable(bits_runner tools/bits_runner.cpp)
    target_link_libraries(bits_runner PRIVATE d3priv_portable)
    target_compile_options(bits_runner PRIVATE -O2)

    # Fase 2 L2c: agregadas recursivas contra as originais, com os descritores
    # reais do exe (roda os inicializadores). Rodar exige o exe.
    add_executable(desc_runner tools/desc_runner.cpp)
    target_link_libraries(desc_runner PRIVATE d3priv_portable)
    target_compile_options(desc_runner PRIVATE -O2)

    # Lote 2d: codificadores de bits (diferencial de bytes + ida-e-volta).
    add_executable(enc_runner tools/enc_runner.cpp)
    target_link_libraries(enc_runner PRIVATE d3priv_portable)
    target_compile_options(enc_runner PRIVATE -O2)

    # Fase 2 L2g: AttributeCompressor e despacho de atributos (tabela real do exe).
    add_executable(attr_runner tools/attr_runner.cpp)
    target_link_libraries(attr_runner PRIVATE d3priv_portable)
    target_compile_options(attr_runner PRIVATE -O2)

    # Fase 3 MOV-A: angulo/quaternion/vetor contra as originais. Rodar exige o exe.
    add_executable(mova_runner tools/mova_runner.cpp)
    target_link_libraries(mova_runner PRIVATE d3priv_portable)
    target_compile_options(mova_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 MOV-B: transform/matriz/intersecao contra as originais.
    add_executable(movb_runner tools/movb_runner.cpp)
    target_link_libraries(movb_runner PRIVATE d3priv_portable)
    target_compile_options(movb_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3b: diferencial dos recv handlers setter fino contra as originais.
    add_executable(handlers_runner tools/handlers_runner.cpp)
    target_link_libraries(handlers_runner PRIVATE d3priv_portable)

    # Fase 3b §Efeito: replay/validação offline do traço D3HDLR (não exige o exe).
    add_executable(handler_replay tools/handler_replay.cpp)
    target_include_directories(handler_replay PRIVATE include)

    # Fase 4: verificacao offline em massa de funcoes TIER A escalares (puras/leaf)
    # do exe. Reimpl portavel na lib (f4_*.cpp); runner diferencial (3 sementes).
    add_executable(f4_runner tools/f4_runner.cpp)
    target_link_libraries(f4_runner PRIVATE d3priv_portable)
    target_compile_options(f4_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)
    # TIER B (arg-ponteiro): harness arena auto-contido (Arena/Rng próprios, não usa
    # core_harness nem a lib). Compila a reimpl f4b.cpp direto.
    add_executable(f4b_runner tools/f4b_runner.cpp src/portable/f4b.cpp)
    target_include_directories(f4b_runner PRIVATE include)
    target_compile_options(f4b_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frentes TIER B FLAT int — runners finos auto-contidos (molde f4b_arena.hpp).
    add_executable(f4b_int_a_runner tools/f4b_int_a_runner.cpp)
    target_include_directories(f4b_int_a_runner PRIVATE include tools)
    target_compile_options(f4b_int_a_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    add_executable(f4b_int_b_runner tools/f4b_int_b_runner.cpp)
    target_include_directories(f4b_int_b_runner PRIVATE include tools)
    target_compile_options(f4b_int_b_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # 2a onda: TIER B ENCADEADO (int a/b/c, float a/b) + leaf_le_global.
    foreach(f4f f4bc_int_a_runner f4bc_int_b_runner f4bc_int_c_runner
                f4bc_float_a_runner f4bc_float_b_runner f4lg_runner
                f4a_int_runner f4a_float_runner
                f4bc_float_b2_runner f4lg_b_runner)
        add_executable(${f4f} tools/${f4f}.cpp)
        target_include_directories(${f4f} PRIVATE include tools)
        target_compile_options(${f4f} PRIVATE -O2 -ffp-contract=off -fno-math-errno)
    endforeach()
    target_compile_options(handler_replay PRIVATE -O2)

    # Fase 3 ANIM-1: curvas/cor/tempo contra as originais. Rodar exige o exe.
    add_executable(anima_runner tools/anima_runner.cpp)
    target_link_libraries(anima_runner PRIVATE d3priv_portable)
    target_compile_options(anima_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 ANIM-2: pose_lerp/transform_aplica contra as originais. Rodar exige o exe.
    add_executable(animb_runner tools/animb_runner.cpp)
    target_link_libraries(animb_runner PRIVATE d3priv_portable)
    target_compile_options(animb_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 ANIM-3: trig/conversao/vertice/spline contra as originais. Rodar exige o exe.
    add_executable(animc_runner tools/animc_runner.cpp)
    target_link_libraries(animc_runner PRIVATE d3priv_portable)
    target_compile_options(animc_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 COL-1: colisao/geometria contra as originais. Rodar exige o exe.
    add_executable(cola_runner tools/cola_runner.cpp)
    target_link_libraries(cola_runner PRIVATE d3priv_portable)
    target_compile_options(cola_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 COL-2: OBB/cilindro/capsula/2D/grade contra as originais. Rodar exige o exe.
    add_executable(colb_runner tools/colb_runner.cpp)
    target_link_libraries(colb_runner PRIVATE d3priv_portable)
    target_compile_options(colb_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 RND-1: render/matriz/cor/util contra as originais. Rodar exige o exe.
    add_executable(rnda_runner tools/rnda_runner.cpp)
    target_link_libraries(rnda_runner PRIVATE d3priv_portable)
    target_compile_options(rnda_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 RND-2: render/util (2D, camera, rng, hash, conversao) contra as originais.
    add_executable(rndb_runner tools/rndb_runner.cpp)
    target_link_libraries(rndb_runner PRIVATE d3priv_portable)
    target_compile_options(rndb_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 TXT-1: texto/string/util contra as originais. Rodar exige o exe.
    add_executable(txta_runner tools/txta_runner.cpp)
    target_link_libraries(txta_runner PRIVATE d3priv_portable)
    target_compile_options(txta_runner PRIVATE -O2)

    # Fase 3 TXT-2: caminho/string/parse contra as originais. Rodar exige o exe.
    add_executable(txtb_runner tools/txtb_runner.cpp)
    target_link_libraries(txtb_runner PRIVATE d3priv_portable)
    target_compile_options(txtb_runner PRIVATE -O2)

    # Fase 3 TXT-3: formatador/escritor/conversao contra as originais. Rodar exige o exe.
    add_executable(txtc_runner tools/txtc_runner.cpp)
    target_link_libraries(txtc_runner PRIVATE d3priv_portable)
    target_compile_options(txtc_runner PRIVATE -O2)

    # Fase 3 TXT-4: views/nomes/ca6xxx/comparadores contra as originais. Rodar exige o exe.
    add_executable(txtd_runner tools/txtd_runner.cpp)
    target_link_libraries(txtd_runner PRIVATE d3priv_portable)
    target_compile_options(txtd_runner PRIVATE -O2)

    # Fase 3 SWEEP-1: hash/rng/cor/spline/stats contra as originais. Rodar exige o exe.
    add_executable(utila_runner tools/utila_runner.cpp)
    target_link_libraries(utila_runner PRIVATE d3priv_portable)
    target_compile_options(utila_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Fase 3 SWEEP-2: texto/pano/transform/geometria/fita/animacao contra as originais.
    add_executable(utilb_runner tools/utilb_runner.cpp)
    target_link_libraries(utilb_runner PRIVATE d3priv_portable)
    target_compile_options(utilb_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela geom: 0x8e0000-0x8fffff  geometria. Rodar exige o exe.
    add_executable(geom_runner tools/geom_runner.cpp)
    target_link_libraries(geom_runner PRIVATE d3priv_portable)
    target_compile_options(geom_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela nav_a: 0x830000-0x85ffff  navegacao parte A. Rodar exige o exe.
    add_executable(nav_a_runner tools/nav_a_runner.cpp)
    target_link_libraries(nav_a_runner PRIVATE d3priv_portable)
    target_compile_options(nav_a_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela nav_b: 0x860000-0x8affff  navegacao parte B. Rodar exige o exe.
    add_executable(nav_b_runner tools/nav_b_runner.cpp)
    target_link_libraries(nav_b_runner PRIVATE d3priv_portable)
    target_compile_options(nav_b_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela codec: 0xa00000-0xa0ffff  regex/codec. Rodar exige o exe.
    add_executable(codec_runner tools/codec_runner.cpp)
    target_link_libraries(codec_runner PRIVATE d3priv_portable)
    target_compile_options(codec_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela fmt_a: 0xc00000-0xc2ffff  hash/formatacao parte A (EXCLUIR FMOD/CRT/cripto). Rodar exige o exe.
    add_executable(fmt_a_runner tools/fmt_a_runner.cpp)
    target_link_libraries(fmt_a_runner PRIVATE d3priv_portable)
    target_compile_options(fmt_a_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela mini: 0x360000-0x36ffff  minimapa. Rodar exige o exe.
    add_executable(mini_runner tools/mini_runner.cpp)
    target_link_libraries(mini_runner PRIVATE d3priv_portable)
    target_compile_options(mini_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Frente paralela domino: 0xe40000-0xe80000  fisica Domino (middleware Blizzard). Rodar exige o exe.
    add_executable(domino_runner tools/domino_runner.cpp)
    target_link_libraries(domino_runner PRIVATE d3priv_portable)
    target_compile_options(domino_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)

    # Domino lotes 3-4 / classe C / classe D.
    foreach(dl domino_b domino_c domino_d)
        add_executable(${dl}_runner tools/${dl}_runner.cpp)
        target_link_libraries(${dl}_runner PRIVATE d3priv_portable)
        target_compile_options(${dl}_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)
    endforeach()

    # Fase 3 PURAS-CORE: runner por lote (tools/<lote>_runner.cpp + core_harness.hpp).
    foreach(lote pano_a fita_a cor_a ui_a)
        add_executable(${lote}_runner tools/${lote}_runner.cpp)
        target_link_libraries(${lote}_runner PRIVATE d3priv_portable)
        target_compile_options(${lote}_runner PRIVATE -O2 -ffp-contract=off -fno-math-errno)
    endforeach()
endif()

# Diferencial: a função 0x140c24b70 do exe (no Unicorn) vs a nossa. Sem D3_EXE ou
# sem Unicorn, o script sai com 77 e o ctest marca PULADO. O teste só é
# registrado se houver um interpretador Python (senão o CI nem o lista — evita
# "Not Run" contado como falha, ex.: agente Windows sem python3).
# Local: configure com -DD3_PY=.venv/bin/python e exporte D3_EXE.
set(D3_PY "python3" CACHE STRING "Python com Unicorn para o teste diferencial da CRC")
if(EXISTS "${D3_PY}")
    set(D3_PY_EXE "${D3_PY}")
else()
    find_program(D3_PY_EXE NAMES ${D3_PY} python3 python)
endif()
if(D3_PY_EXE)
    add_test(NAME crc32_vs_original
             COMMAND ${D3_PY_EXE} ${CMAKE_SOURCE_DIR}/tests/crc32_vs_original.py $<TARGET_FILE:crc_cli>)
    set_tests_properties(crc32_vs_original PROPERTIES SKIP_RETURN_CODE 77)
    add_test(NAME hash_vs_original
             COMMAND ${D3_PY_EXE} ${CMAKE_SOURCE_DIR}/tests/hash_vs_original.py $<TARGET_FILE:hash_cli>)
    set_tests_properties(hash_vs_original PROPERTIES SKIP_RETURN_CODE 77)
    add_test(NAME math_vs_original
             COMMAND ${D3_PY_EXE} ${CMAKE_SOURCE_DIR}/tests/math_vs_original.py $<TARGET_FILE:math_cli>)
    set_tests_properties(math_vs_original PROPERTIES SKIP_RETURN_CODE 77)
    # Arquivos gerados precisam estar em dia com a fonte única (o CI roda o
    # gerador; o agente Windows não tem Python).
    add_test(NAME gen_check COMMAND ${D3_PY_EXE} ${CMAKE_SOURCE_DIR}/tools/gen.py --check)
    # A fonte única recusa linha malformada (colunas, prólogo, retorno, >4 args, repetidos...).
    add_test(NAME gen_valida COMMAND ${D3_PY_EXE} ${CMAKE_SOURCE_DIR}/tests/gen/validacao.py)
endif()
