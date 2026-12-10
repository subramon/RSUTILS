#ifndef __ALMOST_EQ_H
#define __ALMOST_EQ_H
extern bool 
almost_eq_relative_F4(
    float A, 
    float B, 
    float maxRelDiff
    );
extern bool 
almost_eq_relative_F8(
    double A, 
    double B, 
    double maxRelDiff
    );
#endif // __ALMOST_EQ_H
