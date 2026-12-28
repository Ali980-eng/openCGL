#include "cformat/test.h"
#include "cgen/ternary.h"

TEST_MAIN(cgen_ternary);

    tirt balanced = tnull;
    tirt_true(&balanced);
    TEST_EQU(balanced, ttrue);
    TEST_EQU(tirt_not(ttrue), tfalse);
    TEST_EQU(tirt_and(ttrue, tfalse), tfalse);
    TEST_EQU(tirt_or(ttrue, tfalse), ttrue);
    TEST_EQU(tirt_xor(ttrue, ttrue), tfalse);

    utirt unbalanced = ufalse;
    utirt_set_high(&unbalanced, true);
    TEST_EQU(unbalanced, utrue);
    TEST_EQU(utirt_not(utrue), ufalse);
    TEST_EQU(utirt_and(utrue, ufalse), ufalse);
    TEST_EQU(utirt_or(utrue, ufalse), utrue);
    TEST_EQU(utirt_xor(utrue, utrue), ufalse);

    B27 balanced_base = 0;
    b27_set(&balanced_base, 13);
    TEST_EQU(balanced_base, (B27)13);
    TEST_EQU(strcmp(b27_get(0), "(0)"), 0);
    UB27 unbalanced_base = 0;
    ub27_set(&unbalanced_base, 26);
    TEST_EQU(ub27_get(unbalanced_base), 'Q');

    tyrt packed = 0;
    tyrt_set(&packed, (tyrt)42);
    TEST_EQU(packed, (tyrt)42);
    TEST_EQU(tyrt_size(&packed, true), (uint8_t)12);
    TEST_EQU(tyrt_size(&packed, false), (uint8_t)2);

    utyrt unsigned_packed = 0;
    utyrt_set(&unsigned_packed, (utyrt)728);
    TEST_EQU(unsigned_packed, (utyrt)728);
    utyrt_reset(&unsigned_packed);
    TEST_EQU(unsigned_packed, (utyrt)0);

TEST_EXIT(true)