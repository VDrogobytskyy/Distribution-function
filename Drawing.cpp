#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>
#include <sstream>
#include <cmath>

#include "Drawing.h"

void Drawing::Build_distribution_polygon() {
    if (vector_X_P.empty()) return;

    double minX = vector_X_P.front().first;
    double maxX = vector_X_P.front().first;
    double maxP = vector_X_P.front().second;

    for (auto &p : vector_X_P) {
        minX = std::min(minX, p.first);
        maxX = std::max(maxX, p.first);
        maxP = std::max(maxP, p.second);
    }

    const int width = 60;   
    const int height = 20;  


    std::vector<int> x_pos, y_pos;
    for (auto &p : vector_X_P) {
        int x = static_cast<int>((p.first - minX) / (maxX - minX) * (width - 1) + 0.5);
        int y = static_cast<int>(std::round(p.second / maxP * height));
        x_pos.push_back(x);
        y_pos.push_back(y);
    }

    std::vector<std::string> grid(height + 1, std::string(width, ' '));

    for (size_t i = 0; i < vector_X_P.size(); ++i) {
        int x = x_pos[i];
        int y = y_pos[i];
        grid[y][x] = '*';

        if (i > 0) {
            int x0 = x_pos[i - 1], y0 = y_pos[i - 1];
            int dx = x - x0;
            int dy = y - y0;
            int steps = std::max(std::abs(dx), std::abs(dy));
            for (int s = 1; s < steps; ++s) {
                int xi = x0 + s * dx / steps;
                int yi = y0 + s * dy / steps;
                if (grid[yi][xi] == ' ') {
                    if (dy > 0) grid[yi][xi] = '/';
                    else if (dy < 0) grid[yi][xi] = '\\';
                    else grid[yi][xi] = '-';
                }
            }
        }
    }

    for (int y = height; y >= 0; --y) {
        std::cout << std::setw(4) << std::fixed << std::setprecision(2) << (maxP * y / height)
                  << " |" << grid[y] << "\n";
    }

    std::cout << "     ";
    for (int i = 0; i < width; ++i) std::cout << "-";
    std::cout << "\n";

    std::string x_labels(width, ' ');
    for (size_t i = 0; i < vector_X_P.size(); ++i) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << vector_X_P[i].first;
        std::string label = oss.str();

        int start_pos = std::min(x_pos[i], width - (int)label.size());
        for (size_t j = 0; j < label.size(); ++j) {
            x_labels[start_pos + j] = label[j];
        }
    }
    std::cout << "      " << x_labels << "\n";
}

void Drawing::Build_distribution_function_graph() {
    if (distribution_function_vector.empty()) return;

    double minX = distribution_function_vector.front().first;
    double maxX = distribution_function_vector.front().first;

    for (auto &p : distribution_function_vector) {
        minX = std::min(minX, p.first);
        maxX = std::max(maxX, p.first);
    }

    const int width = 60;  
    const int height = 20; 

    std::vector<int> x_pos, y_pos;
    for (auto &p : distribution_function_vector) {
        int x = static_cast<int>((p.first - minX) / (maxX - minX) * (width - 1) + 0.5);
        int y = static_cast<int>(std::round(p.second * height));
        x_pos.push_back(x);
        y_pos.push_back(y);
    }

    std::vector<std::string> grid(height + 1, std::string(width, ' '));

    for (size_t i = 1; i < distribution_function_vector.size(); ++i) {
        int x0 = x_pos[i-1], y0 = y_pos[i-1];
        int x1 = x_pos[i],   y1 = y_pos[i];

        for (int x = x0; x <= x1; ++x)
            grid[y0][x] = '-';

        if (y1 != y0) {
            int y_start = std::min(y0, y1);
            int y_end   = std::max(y0, y1);
            for (int y = y_start; y <= y_end; ++y)
                grid[y][x1] = '|';
        }

        grid[y1][x1] = '*';
    }

    for (int y = height; y >= 0; --y) {
        std::cout << std::setw(4) << std::fixed << std::setprecision(2)
                  << (static_cast<double>(y)/height) << " |" << grid[y] << "\n";
    }

    std::cout << "     ";
    for (int i = 0; i < width; ++i) std::cout << "-";
    std::cout << "\n";

    std::string x_labels(width, ' ');
    for (size_t i = 0; i < distribution_function_vector.size(); ++i) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << distribution_function_vector[i].first;
        std::string label = oss.str();

        int start_pos = std::min(x_pos[i], width - (int)label.size());
        for (size_t j = 0; j < label.size(); ++j)
            x_labels[start_pos + j] = label[j];
    }

    std::cout << "      " << x_labels << "\n";
}


void Drawing::Showing_all_calculation(){
    Calc_Mathematical_expectation();
    Calc_Dispersion();
    Calc_Moda();
    double deviation = sqrt(Dispersion);
    std::cout << std::endl;
    std::cout << "M(X) = " << Mathematical_expectation << std::endl;
    std::cout << "D(X) = " << std::fixed << std::setprecision(4) << Dispersion << std::endl;
    std::cout << "∂(X) = " << std::fixed << std::setprecision(4) << deviation << std::endl;
    std::cout << "Mo = " << std::fixed << std::setprecision(4) << Moda << std::endl;
}