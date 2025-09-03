
#ifndef MDB_EXPLORER_H
#define MDB_EXPLORER_H

class UnitTranslator;
class MDBExplorer;

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/x.H>
#include "MDBEState.hpp"


class UnitTranslator {
public:
	double vx;
	double vy;
	double vheight;
	int width;
	int height;

	double convert_x_ui_to_virtual(int uix);
	double convert_y_ui_to_virtual(int uiy);
	double convert_length_ui_to_virtual(int uilength);
};



class MDBExplorer: public Fl_Box {
// private:
public:
	bool cache_needs_refresh = true;
	bool has_cache = false;
	Fl_Offscreen cached_image;
	int cached_image_w;
	int cached_image_h;
	void refresh_cache();

	UnitTranslator ut;

	MDBEState* current_state = nullptr;
	void set_current_state(MDBEState* new_state);

	
	int max_iteration = 50;
	Fl_Color colors[256];

public:
	
	

	MDBExplorer();
	~MDBExplorer();

	void draw() override;
	int handle(int event_id) override;
	
};







#endif

