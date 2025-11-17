#include "Calculation.h"

#include <iostream>
#include <vector>
#include <limits>
#include <algorithm> 
#include <iomanip>
#include <cmath>

Calculation::Calculation(int x) : vec_len(x) {
    vector_X_P.reserve(vec_len);
}

void Calculation::Vector_filling(bool value){

    if(value){
        if(vec_len < 0){
        throw std::runtime_error("Incorrect vector len");
        }

        vector_X_P.clear();
        vector_X_P.reserve(vec_len);

        double temp_for_filling_1 = std::numeric_limits<double>::min(), temp_for_filling_2 = std::numeric_limits<double>::min();

        for(int i = 0; i < vec_len; i++){
            
            std::cout << "Enter value for X[" << i + 1 << "]: ";
            while (!(std::cin >> temp_for_filling_1)) {
                std::cout << "Invalid input, you must enter a number!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            std::cout << "Enter value for P[" << i + 1 << "]: ";
            while (!(std::cin >> temp_for_filling_2)) {
                std::cout << "Invalid input, you must enter a number!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            
            vector_X_P.emplace_back(temp_for_filling_1, temp_for_filling_2);
        }

    }else{
        if(vec_len < 0){
            throw std::runtime_error("Incorrect vector len");
        }

        std::cout << "So you have chosen variant where first p is unknown" << std::endl;
        vector_X_P.clear();
        vector_X_P.reserve(vec_len);

        double temp_for_filling_1 = std::numeric_limits<double>::min(), temp_for_filling_2 = std::numeric_limits<double>::min();

        for(int i = 0; i < vec_len; i++){
            if(i != 0){
                std::cout << "Enter value for X[" << i + 1 << "]: ";
                while (!(std::cin >> temp_for_filling_1)) {
                    std::cout << "Invalid input, you must enter a number!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                std::cout << "Enter value for P[" << i + 1 << "]: ";
                while (!(std::cin >> temp_for_filling_2)) {
                    std::cout << "Invalid input, you must enter a number!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                
                vector_X_P.emplace_back(temp_for_filling_1, temp_for_filling_2);

            }else{
                std::cout << "P[1] = unknown" << std::endl;
                std::cout << "Enter value for X[" << i + 1 << "]: ";
                while (!(std::cin >> temp_for_filling_1)) {
                    std::cout << "Invalid input, you must enter a number!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                temp_for_filling_2 = std::numeric_limits<double>::min();
                vector_X_P.emplace_back(temp_for_filling_1, temp_for_filling_2);
            }

        }

    }

}

bool Calculation::Checking_P_values(){
    if(vector_X_P.empty()){
        throw std::runtime_error("Vector is empty");
    }
    
    double P = 0;
    double value_to_find = std::numeric_limits<double>::min();

    bool found = false;
    for (const auto& pr : vector_X_P) {
        if (pr.second == value_to_find) {
            found = true;
            break;
        }
    }

    if(found){
        for (auto it = vector_X_P.begin() + 1; it != vector_X_P.end(); ++it) {
            P += it->second;
            if(P != 1.0 && P < 1.0){
                vector_X_P.begin()->second = (1.0 - P);
                
            }
            
        }
        P = P + vector_X_P.begin()->second;
    }else{
        for(auto &x : vector_X_P){
            P = P + x.second;
        }

    }

    if(P != 1.0){
        return false;
    }

    return true;
}


void Calculation::build_distribution_function(){
    distribution_function_vector.clear();
    distribution_function_vector.reserve(vec_len + 1);

    distribution_function_vector.push_back({vector_X_P[0].first, 0.0});

    double cumulative = 0.0;

    for(int i = 0; i < vec_len; i++){
        cumulative += vector_X_P[i].second; 
        distribution_function_vector.push_back({vector_X_P[i].first, cumulative});
    }

    distribution_function_vector.back().second = 1.0;

    std::cout << "So lets see our distribution function :" << std::endl;

    std::cout << "P = 0.00,  X < " << vector_X_P[0].first << std::endl;

    for(int i = 1; i < distribution_function_vector.size() - 1; ++i){
        std::cout << "P = " << distribution_function_vector[i].second
                  << ", " << vector_X_P[i-1].first
                  << " <= X < " << vector_X_P[i].first << std::endl;
    }

    std::cout << "P = 1.00, " << vector_X_P.back().first << " <= X" << std::endl;
}


void Calculation::Calc_Mathematical_expectation(){
    for(auto it = vector_X_P.begin(); it != vector_X_P.end(); ++it){
        Mathematical_expectation = Mathematical_expectation + (it->first * it->second);
    }
}

void Calculation::Calc_Dispersion(){
    for(auto it = vector_X_P.begin(); it != vector_X_P.end(); ++it){
        Dispersion = Dispersion + (std::pow(it->first, 2) * it->second);
    }
    Dispersion = Dispersion - std::pow(Mathematical_expectation, 2);
}

void Calculation::Calc_Moda(){
    if (vector_X_P.empty()) {
        throw std::runtime_error("Empty data vector");
    }

    double Max_P = std::numeric_limits<double>::lowest();

    for(auto s = vector_X_P.begin(); s != vector_X_P.end(); ++s){
        if(s->second > Max_P){
            Max_P = s->second;
            Moda = s->first;
        }
    }

}

void Calculation::Show_vector() const{
    int count = 1;
    for(auto x : vector_X_P){
        
        std::cout << "X" << count << " - " << x.first << "  " << "P" << count << " - " << x.second << std::endl;
        count++;
    }
}

const std::vector<std::pair<double, double> > &Calculation::get_vec() const{
    return vector_X_P;
}