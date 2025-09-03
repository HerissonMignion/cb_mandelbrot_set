

#include "MainWindow.hpp"
#include "MDBExplorer.hpp"


MainWindow::MainWindow(): fmw() {
	this->fmw.make_window();

	this->mdbe = new MDBExplorer();
	this->fmw.main_pack->add(*this->mdbe);
	this->fmw.main_pack->resizable(*this->mdbe);

	this->fmw.btn_refresh->callback([](Fl_Widget* widget, void* arg) {
		MainWindow* this2 = (MainWindow*)arg;
		this2->mdbe->cache_needs_refresh = true;
		this2->mdbe->redraw();
	}, this);

	this->fmw.iteration_spinner->callback([](Fl_Widget* widget, void* arg) {
		MainWindow* this2 = (MainWindow*)arg;
		int value = (int)this2->fmw.iteration_spinner->value();
		// printf("callback called %d\n", value);
		this2->mdbe->max_iteration = value;
	}, this);
}
MainWindow::~MainWindow() {
	// TODO: est-ce que c'esf fltk qui va détruire mdbe?
}


void MainWindow::show() {
	this->fmw.main_window->show();
}

