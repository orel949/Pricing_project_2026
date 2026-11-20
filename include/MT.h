#pragma once
#include<random>

class MT{
    private:
        MT(); //We set the constructor to private to have a unique instance
        std::mt19937 generator;
        std::uniform_real_distribution<double> uniform_distrib;
        std::normal_distribution<double> normal_distrib;
        static MT& get_instance(){ //method to get the unique instance
            static MT instance;
            return instance;
        }
        //We delete copy and affectation to be sure to have a unique instance
        MT(const MT&) = delete;
        MT& operator=(const MT&) = delete;
    public:
        static double rand_unif();
        static double rand_norm();
};