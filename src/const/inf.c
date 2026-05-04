#include <mathlib/constants.h>
#include <stdint.h>
#include <string.h>

static double make_inf(void) {
    uint64_t bits = 0x7FF0000000000000ULL;  /* +Infinity */
    double x;
    memcpy(&x, &bits, sizeof x);
    return x;
}

const double ML_INF = make_inf();