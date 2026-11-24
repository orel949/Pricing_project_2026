#include "MT.h"

MT::MT() : generator(2026), uniform_distrib(0.0, 1.0), normal_distrib(0.0, 1.0) {}

double MT::rand_unif() {
    MT& instance = MT::get_instance();
    return instance.uniform_distrib(instance.generator);
}
double MT::rand_norm() {
    MT& instance = MT::get_instance();
    return instance.normal_distrib(instance.generator);
}
