#ifndef __MATHS_H
#define __MATHS_H
#include "at32f403a_407.h"

int16_t limit(int16_t x,int16_t max,int16_t min);
float float_limit(float x,float max,float min);
signed long limit_long(signed long x,signed long max,signed long min);
int16_t int16_t_abs(int16_t x);
signed long long_abs(signed long x);
float float_abs(float x);			// ¾ø¶ÔÖµ¼ÆËã

#endif


