#include <mathlib/constants.h>
#include <stdint.h>
#include <string.h>

static double make_nan() {
    uint64_t bits = 0x7FF8000000000001ULL;
    double x;
    memcpy(&x, &bits, sizeof(x));
    return x;
}

const double ML_NAN = make_nan();