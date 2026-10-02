#ifndef CVAR_MATH_H
#define CVAR_MATH_H
#include "types.h"

#define square(x) ((x) * (x))
#define cube(x) (square((x)) * (x))
#define quad(x) (square((x)) * square((x)))
#define abs(x) ((x) > 0 ? (x) : -(x))

#endif
