#include <math.h>
#include <mathlib/trig.h>
#include <mathlib/constants.h>

double ml_cos(double x) {

    if (isnan(x)) {
        return x;
    }
    if (isinf(x)) {
        return ML_NAN;
    }

    x = remainder(x, ML_TWO_PI);

    if (x > ML_HALF_PI) {
        x = ML_PI - x;
    }
    else if (x < -ML_HALF_PI) {
        x = -ML_PI - x;
    }

    double x2 = x * x;

    return 1 + x2 * (-1.0/2.0 + x2 * ( 1.0/24.0 + x2 * (-1.0/720.0 + x2 * ( 1.0/40320.0 + x2 * (-1.0/3628800.0)))));

}