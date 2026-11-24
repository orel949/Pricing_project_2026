#pragma once
#include<random>

class MT{
    private:
        MT(); //We set the constructor to private to have a unique instance, no MT object can be created outside the class
        std::mt19937 generator;
        std::uniform_real_distribution<double> uniform_distrib;
        std::normal_distribution<double> normal_distrib;
        //static allow us to call the fonction without creating a MT instance
        static MT& get_instance(){ //method to get the unique instance
            static MT instance; //the same instance is returned on every call. Without it, a new instance would be created
            return instance; //at each call, restarting from the same seed, so every random number would be identical
        }
        //We forbid copy and assignment to be sure to have a unique instance
        MT(const MT&) = delete;
        MT& operator=(const MT&) = delete;
    public:
        static double rand_unif();
        static double rand_norm();
};