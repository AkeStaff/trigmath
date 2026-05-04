#include <mathlib/misc.h>
#include <mathlib/constants.h>

double ml_remainder(double x, double y) {

    if(isnan(x) || isnan(y)) {
        return ML_NAN;
    }

    if(isinf(x) || y == 0.0) {

    }

}