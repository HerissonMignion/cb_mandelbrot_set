
#include <stdio.h>
#include "MDBEState.hpp"
// #include <FL/Fl.H>
#include <FL/Enumerations.H>
#include <FL/fl_draw.H>


void MDBENullState::draw(MDBExplorer* mdbe) {
	if (mdbe->has_cache) {
		fl_copy_offscreen(mdbe->x(), mdbe->y(), mdbe->cached_image_w, mdbe->cached_image_h, mdbe->cached_image, 0, 0);
	}
}

int MDBENullState::handle(MDBExplorer* mdbe, int event_id) {
	if (event_id == FL_ENTER) {
		return 1;
	}
	else if (event_id == FL_LEAVE) {
		return 1;
	}
	else if (event_id == FL_MOUSEWHEEL) {
		// TODO: exporter ça dans son propre state
		// printf("mouse wheel %d\n", Fl::event_dy());
		// "down is positive"
		double factor = 1.225;
		if (Fl::event_dy() < 0) {
			factor = 1 / factor;
		}
		mdbe->ut.vheight *= factor;
		mdbe->cache_needs_refresh = true;
		mdbe->redraw();
	}
	else if (event_id == FL_PUSH) {
		// MDBEMoveState* asdf = new MDBEMoveState(Fl::event_x(), Fl::event_y());
		mdbe->set_current_state(new MDBEMoveState(Fl::event_x(), Fl::event_y()));
		mdbe->redraw();
		return 1;
	}
	return 0;
}




MDBEMoveState::MDBEMoveState(int startx, int starty): startx(startx), starty(starty), mousex(startx), mousey(starty) {
	
}

void MDBEMoveState::draw(MDBExplorer* mdbe) {
	MDBEMoveState* this2 = (MDBEMoveState*)mdbe->current_state;
	if (mdbe->has_cache) {
		// fl_copy_offscreen(mdbe->x(), mdbe->y(), mdbe->cached_image_w, mdbe->cached_image_h, mdbe->cached_image, 0, 0);

		int dx = this2->mousex - this2->startx;
		int dy = this2->mousey - this2->starty;
		fl_copy_offscreen(mdbe->x() + dx, mdbe->y() + dy, mdbe->cached_image_w, mdbe->cached_image_h, mdbe->cached_image, 0, 0);

		int uiradius = 2;
		fl_color(FL_BLUE);
		fl_rectf(this2->startx - uiradius, this2->starty - uiradius, uiradius * 2, uiradius * 2);
		fl_rectf(this2->mousex - uiradius, this2->mousey - uiradius, uiradius * 2, uiradius * 2);

		fl_color(FL_RED);
		fl_rectf(mdbe->x() + mdbe->w() / 2 - uiradius, mdbe->y() + mdbe->h() / 2 - uiradius, uiradius * 2, uiradius * 2);
		
	}
}

int MDBEMoveState::handle(MDBExplorer* mdbe, int event_id) {
	MDBEMoveState* this2 = (MDBEMoveState*)mdbe->current_state;
	if (event_id == FL_ENTER) {
		return 1;
	}
	else if (event_id == FL_LEAVE) {
		return 1;
	}
	else if (event_id == FL_DRAG) {
		// printf("drag\n");
		this2->mousex = Fl::event_x();
		this2->mousey = Fl::event_y();
		mdbe->redraw();
	}
	else if (event_id == FL_RELEASE) {
		int dx = this2->mousex - this2->startx;
		int dy = this2->mousey - this2->starty;
		mdbe->ut.vx -= mdbe->ut.convert_length_ui_to_virtual(dx);
		mdbe->ut.vy += mdbe->ut.convert_length_ui_to_virtual(dy);

		mdbe->set_current_state(new MDBENullState());
		mdbe->cache_needs_refresh = true;
		mdbe->redraw();
		return 1;
	}
	return 0;
}




