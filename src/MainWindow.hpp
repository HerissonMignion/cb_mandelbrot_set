
#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "fluid.h"
#include "MDBExplorer.hpp"

class MainWindow {
private:
	FluidMainWindow fmw;
	MDBExplorer* mdbe;

public:
	MainWindow();
	~MainWindow();

	void show();
};





#endif

