#include <math.h>
#include <mathlib/trig.h>
#include <mathlib/constants.h>

double ml_tan(double x) {

    if (isnan(x)) {
        return x;
    }
    if (isinf(x)) {
        return ML_NAN;
    }

    x = remainder(x, ML_TWO_PI);

    if (fabs(x) == ML_HALF_PI) {
        return ML_NAN;
    }

    double s = ml_sin(x);
    double c = ml_cos(x);

    return s / c;
}