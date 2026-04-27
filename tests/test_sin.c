#include <stdio.h>
#include <math.h>
#include <mathlib/trig.h>

#define EPS 1e-5

int test_sin(void) {
    int failed = 0;

    for (double x = -10; x <= 10; x += 0.01)
    {
        double ref = sin(x);
        double mine = ml_sin(x);

        double err = fabs(ref - mine);

        // libm-style scaled tolerance
        double tol = EPS * fmax(1.0, fabs(ref));

        if (err > tol)
        {
            printf("[sin] FAIL x=%f err=%e (tol=%e)\n", x, err, tol);
            failed++;
        }
    }

    printf("[sin] done\n");

    return failed ? 1 : 0;
}