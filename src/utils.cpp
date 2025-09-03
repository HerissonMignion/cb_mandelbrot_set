

#include "utils.hpp"
#include <complex>



// return -1 si ça semble être dans le mandelbrot set
int compute_mandelbrot(double vx, double vy, int maxloop) {
	std::complex<double> start(vx, vy);
	std::complex<double> current = start;
	int loop_count = 0;
	while (loop_count <= maxloop) {
		if (current.imag() * current.imag() + current.real() * current.real() >= 4) {
			return loop_count;
		}
		loop_count++;
		current *= current;
		current += start;
	}
	return -1;
}





