#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>

#include "Calculation.h"
#include "Drawing.h"


int inputValidation(const std::string& prompt, int limit) noexcept{
    int input;
    while(true){
        std::cout << prompt;
        if(std::cin >> input && input > 0 && input < limit){
            break;
        }else{
            std::cout << "Invalid input, you must to enter number and higher than zero!" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        }
    }
    return input;
}


int main(void){
    std::cout << std::endl;
    int X_amount = inputValidation("Enter an amount of <X> you want to use: ", INT_MAX);

    Drawing Cals_obj(X_amount);


    int P_choice = inputValidation("If you want to add all p-values type 1,\nif you type any other number first p-value will be unknown:", INT_MAX);
    if(P_choice == 1){
        Cals_obj.Vector_filling(true);

        while(!Cals_obj.Checking_P_values()){
            std::cout << "Sum of P values has to = 1" << std::endl;
            Cals_obj.Vector_filling(true);
        }
    }else{
        Cals_obj.Vector_filling(false);

        while(!Cals_obj.Checking_P_values()){
            std::cout << "Sum of P values has to = 1" << std::endl;
            Cals_obj.Vector_filling(false);
        }
    }

    std::cout << "So we have this kind of values:" << std::endl;
    Cals_obj.Show_vector();
    

    int user_choice;

    do{
        user_choice = inputValidation("1 - Build distribution polygon\n2 - Build distribution function and graph\n3 - Calc values\n4 - Exit\n", 5);
        switch (user_choice){
            case 1:
                std::cout << std::endl;
                Cals_obj.Build_distribution_polygon();
                std::cout << std::endl;
                break;
            case 2:
                std::cout << std::endl;
                Cals_obj.build_distribution_function();
                std::cout << std::endl;
                Cals_obj.Build_distribution_function_graph();
                std::cout << std::endl;
                break;
            case 3:
                std::cout << std::endl;
                Cals_obj.Showing_all_calculation();
                std::cout << std::endl;
                break;
            default:
                break;
        }

    }while(user_choice != 4);


    return 0;
}