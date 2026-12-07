#include "maths.h"

//数值限制
int16_t limit(int16_t x,int16_t max,int16_t min)
{
	if(x>max)
		x=max;
	else if(x<min)
		x=min;
	return x;
}

float float_limit(float x,float max,float min)
{
	if(x>max)
		x=max;
	else if(x<min)
		x=min;
	return x;
}

signed long limit_long(signed long x,signed long max,signed long min)
{
	if(x>max)
		x=max;
	else if(x<min)
		x=min;
	return x;
}

int16_t int16_t_abs(int16_t x)			// 绝对值计算
{
	if(x < 0)
		x=-x;
	return x;
}

signed long long_abs(signed long x)			// 绝对值计算
{
	if(x < 0)
		x=-x;
	return x;
}

float float_abs(float x)			// 绝对值计算
{
	if(x < 0)
		x=-x;
	return x;
}

