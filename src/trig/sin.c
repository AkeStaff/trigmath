#include <math.h>
#include <mathlib/trig.h>
#include <mathlib/constants.h>

double ml_sin(double x) {
    
    if (isnan(x)) {
        return x;
    }
    if (isinf(x)) {
        return NAN;
    }

    x = fmod(x, ML_TWO_PI);

    if (x > ML_PI) {
        x-= ML_TWO_PI;
    }
    if (x < -ML_PI) {
        x += ML_TWO_PI;
    }

    if (x > ML_HALF_PI) {
        x = ML_PI - x;
    }
    else if (x < - ML_HALF_PI) {
        x = -ML_PI -x;
    }

    double x2 = x * x;

    return x * (1 + x2 * (-1.0/6.0 + x2 * (1.0/120.0 + x2 * (-1.0/5040.0))));

}