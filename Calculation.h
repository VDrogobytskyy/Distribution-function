#ifndef CALCULATION_H
#define CALCULATION_H

#include <vector>

class Calculation{
    protected:
        int vec_len;
        double Mathematical_expectation = 0.0;
        double Dispersion = 0.0;
        double Moda = 0.0;
        std::vector<std::pair<double, double> > vector_X_P;
        std::vector<std::pair<double, double> > distribution_function_vector;

    public:
        explicit Calculation(int x);

        void Vector_filling(bool value);
        bool Checking_P_values();

        void build_distribution_function();
        void Calc_Mathematical_expectation();
        void Calc_Dispersion();
        void Calc_Moda();
        
        void Show_vector() const;

        const std::vector<std::pair<double, double>>& get_vec() const;
        
};




#endif