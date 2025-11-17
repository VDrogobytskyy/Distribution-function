#ifndef DRAWING_H
#define DRAWING_H

#include "Calculation.h"

class Drawing : public Calculation{
    public:
        void Build_distribution_polygon(); 
        Drawing(int x) : Calculation(x) {} 
        void Build_distribution_function_graph();
        void Showing_all_calculation();
};



#endif