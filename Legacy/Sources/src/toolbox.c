#include <math.h>

float lerp(float a, float b, float f)
{
    return a * (1.0 - f) + (b * f);
}

double flattened_function(double x, double limit, double slope_factor, double transition_smoothness) {
    return limit * tanh((slope_factor * x) / (transition_smoothness + fabs(x)));
}

/*
Debug printfs :

printf("Impactor \n x: %f, y: %f w: %f h: %f\n Target \n x: %f, y: %f w: %f h: %f\n",
    impactorNextRect.x,
    impactorNextRect.y,
    impactorNextRect.w,
    impactorNextRect.h,
    targetNextRect.x,
    targetNextRect.y,
    targetNextRect.w,
    targetNextRect.h
);
printf("NextposY: %f\n", targetNextPos.y);
printf("dir : %d\n", direction);
Vector2 test = resolveEntityPosition(target, NEXT_POSITION);
printf("testY: %f", test.y);
*/