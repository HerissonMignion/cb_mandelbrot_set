

#include <FL/Enumerations.H>
#include <FL/Fl.H>
// #include <FL/x.H>
#include <FL/fl_draw.H>
#include "MDBExplorer.hpp"
#include <stdio.h>
#include "MDBEState.hpp"
#include "utils.hpp"






double UnitTranslator::convert_x_ui_to_virtual(int uix) {
	return this->vx + (((double)uix - ((double)this->width / 2)) * (this->vheight / (double)this->height));
}
double UnitTranslator::convert_y_ui_to_virtual(int uiy) {
	return this->vy + (((double)this->height / 2) - (double)uiy) * (this->vheight / (double)this->height);
}
double UnitTranslator::convert_length_ui_to_virtual(int uilength) {
	return (double)uilength / (double)this->height * this->vheight;
}




void MDBExplorer::set_current_state(MDBEState *new_state) {
	if (this->current_state != nullptr) {
		delete this->current_state;
		this->current_state = nullptr;
	}
	this->current_state = new_state;
}



static void compute_mdb_quad(
	int w, int h, unsigned char* computed, double* x_map, double* y_map,
	bool has_parent, int x_min, int x_max, int y_min, int y_max, int max_iteration) {

	// fonction récursive pour diviser le drawing avec un minimum de
	// rectangle selon les bordure des rectangles.
	
	// x_max est le x_min du prochain. pareil pour y.

	if (!has_parent) {
		// haut et bas
		double vy0 = y_map[0];
		double vyh = y_map[h - 1];
		for (int px = 0; px < w; px++) {
			double vx = x_map[px];
			int ans0 = compute_mandelbrot(vx, vy0, max_iteration) * 255 / max_iteration;
			int ansh = compute_mandelbrot(vx, vyh, max_iteration) * 255 / max_iteration;
			if (ans0 < 0) ans0 = 0;
			if (ansh < 0) ansh = 0;
			computed[px] = (unsigned char)ans0;
			computed[(h - 1) * w + px] = (unsigned char)ansh;
			fl_color(fl_rgb_color(ans0, ans0, ans0));
			fl_point(px, 0);
			fl_color(fl_rgb_color(ansh, ansh, ansh));
			fl_point(px, h - 1);
		}

		// gauche droite
		double vx0 = x_map[0];
		double vxw = x_map[w - 1];
		for (int py = 1; py < h - 1; py++) {
			double vy = y_map[py];
			int ans0 = compute_mandelbrot(vx0, vy, max_iteration) * 255 / max_iteration;
			int answ = compute_mandelbrot(vxw, vy, max_iteration) * 255 / max_iteration;
			if (ans0 < 0) ans0 = 0;
			if (answ < 0) answ = 0;
			computed[py * w] =  (unsigned char)ans0;
			computed[py * w + w - 1] = (unsigned char)answ;
			fl_color(fl_rgb_color(ans0, ans0, ans0));
			fl_point(0, py);
			fl_color(fl_rgb_color(answ, answ, answ));
			fl_point(w - 1, py);
		}
	}

	int min_size = 5; // MAYBE TODO: en faire un define puisqu'on est en c/c++

	bool must_split = false;
	bool borders_equal = false;
	bool big_enough_for_split = x_max - x_min > min_size && y_max - y_min > min_size;

	if (!has_parent) {
		must_split = true;
	}
	else {

		// // pour testes seulement
		// if (x_max - x_min > 10 && y_max - y_min > 10) {
		// 	must_split = true;
		// }

		// ici on check si toutes les bordure sont 

		unsigned char reference = computed[y_min * w + x_min];
		borders_equal = true;
		for (int px = x_min; px <= x_max; px++) {
			if (computed[y_min * w + px] != reference) {
				borders_equal = false;
				break;
			}
			if (computed[y_max * w + px] != reference) {
				borders_equal = false;
				break;
			}
		}
		if (borders_equal) {
			for (int py = y_min + 1; py < y_max; py++) {
				if (computed[py * w + x_min] != reference) {
					borders_equal = false;
					break;
				}
				if (computed[py * w + x_max] != reference) {
					borders_equal = false;
					break;
				}
			}
		}

		if (!borders_equal) {
			must_split = big_enough_for_split;
		}

	}

	if (must_split) {
		// on commence par calculer la "croix" qui sépare notre cadran
		// en 4.
		int x_middle = (x_min + x_max) / 2;
		int y_middle = (y_min + y_max) / 2;
		for (int py = y_min + 1; py < y_max; py++) {
			int ans = compute_mandelbrot(x_map[x_middle], y_map[py], max_iteration) * 255 / max_iteration;
			if (ans < 0) ans = 0;
			computed[py * w + x_middle] = (unsigned char)ans;
			fl_color(fl_rgb_color(ans, ans, ans));
			fl_point(x_middle, py);
		}
		for (int px = x_min + 1; px < x_max; px++) {
			if (px == x_middle)
				continue;
			int ans = compute_mandelbrot(x_map[px], y_map[y_middle], max_iteration) * 255 / max_iteration;
			if (ans < 0) ans = 0;
			computed[y_middle * w + px] = (unsigned char)ans;
			fl_color(fl_rgb_color(ans, ans, ans));
			fl_point(px, y_middle);
		}

		compute_mdb_quad(w, h, computed, x_map, y_map, true, x_min, x_middle, y_min, y_middle, max_iteration);
		compute_mdb_quad(w, h, computed, x_map, y_map, true, x_min, x_middle, y_middle, y_max, max_iteration);
		compute_mdb_quad(w, h, computed, x_map, y_map, true, x_middle, x_max, y_min, y_middle, max_iteration);
		compute_mdb_quad(w, h, computed, x_map, y_map, true, x_middle, x_max, y_middle, y_max, max_iteration);
	}
	else {
		if (borders_equal) {
			unsigned char reference = computed[y_min * w + x_min];
			fl_color(fl_rgb_color(reference, reference, reference));
			for (int py = y_min + 1; py < y_max; py++) {
				for (int px = x_min + 1; px < x_max; px++) {
					fl_point(px, py);
				}
			}
		}
		// on ne doit pas splitter, mais les bordure ne sont pas
		// uniforme, alors on doit calculer toutes nos pixels.
		else {
			for (int py = y_min + 1; py < y_max; py++) {
				for (int px = x_min + 1; px < x_max; px++) {
					int ans = compute_mandelbrot(x_map[px], y_map[py], max_iteration) * 255 / max_iteration;
					if (ans < 0) ans = 0;
					fl_color(fl_rgb_color(ans, ans, ans));
					fl_point(px, py);
				}
			}
		}
	}
}

void MDBExplorer::refresh_cache() {
	if (this->has_cache) {
		fl_delete_offscreen(this->cached_image);
	}

	int w = this->w();
	int h = this->h();
	this->cached_image_w = w;
	this->cached_image_h = h;
	this->ut.width = w;
	this->ut.height = h;
	this->cached_image = fl_create_offscreen(w, h);

	{
		fl_begin_offscreen(this->cached_image);

		// fl_draw_box(FL_NO_BOX, 0, 0, w, h, FL_BLUE);
		fl_color(FL_BLUE);
		fl_rectf(0, 0, w, h);

		// faudrait en faire une constante
		int grid_size = 30;

		// MAYBE TODO: safety check pour w ou h plus petit que 0? mais
		// la fenêtre a une taille minimal qui empêche cela.
		unsigned char* computed = new unsigned char[w * h];
		double* x_map = new double[w];
		double* y_map = new double[h];
		for (int px = 0; px < w; px++) {
			x_map[px] = this->ut.convert_x_ui_to_virtual(px);
		}
		for (int py = 0; py < h; py++) {
			y_map[py] = this->ut.convert_y_ui_to_virtual(py);
		}

		// for (int i = 0; i < w * h; i++) {
		// 	computed[i] = 0;
		// }


		// for (int py = 0; py < h; py++) {
		// 	double vy = this->ut.convert_y_ui_to_virtual(py);
		// 	for (int px = 0; px < w; px++) {
		// 		double vx = this->ut.convert_x_ui_to_virtual(px);

		// 		int ans = compute_mandelbrot(vx, vy, this->max_iteration);
		// 		if (ans < 0) {
		// 			fl_color(FL_BLACK);
		// 		}
		// 		else {
		// 			// fl_color(FL_WHITE);
		// 			int index = ans * 255 / this->max_iteration;
		// 			fl_color(this->colors[index]);
		// 		}
		// 		fl_point(px, py);
		// 	}
		// }

		
		compute_mdb_quad(w, h, computed, x_map, y_map, false, 0, w - 1, 0, h - 1, this->max_iteration);
		

		
		delete[] computed;
		delete[] x_map;
		delete[] y_map;

		fl_end_offscreen();
	}

	this->cache_needs_refresh = false;
	this->has_cache = true;
}


MDBExplorer::MDBExplorer(): Fl_Box(0, 0, 10, 10), ut() {
	this->current_state = new MDBENullState();
	this->ut.vx = 0;
	this->ut.vy = 0;
	this->ut.vheight = 4;
	this->ut.width = 10;
	this->ut.height = 10;

	for (int i = 0; i < 255; i++) {
		this->colors[i] = fl_rgb_color(i, i, i);
	}
}

MDBExplorer::~MDBExplorer() {
	if (this->has_cache) {
		fl_delete_offscreen(this->cached_image);
	}
	if (this->current_state != nullptr) {
		delete this->current_state;
		this->current_state = nullptr;
	}
}

void MDBExplorer::draw() {
	fl_push_clip(x(), y(), w(), h());

	// fl_draw_box(FL_UP_BOX, x(), y(), w(), h(), FL_BLACK);
	fl_color(FL_DARK3);
	fl_rectf(x(), y(), w(), h());

	// printf("%d %d\n", x(), y());

	if (this->cache_needs_refresh) {
		this->refresh_cache();
	}

	// if (this->has_cache) {
	// 	fl_copy_offscreen(x(), y(), this->cached_image_w, this->cached_image_h, this->cached_image, 0, 0);
	// }
	if (this->current_state != nullptr) {
		this->current_state->draw(this);
	}
	
	
	// fl_color(FL_BLUE);
	// fl_rectf(0, 0, w(), h());

	fl_pop_clip();
}

int MDBExplorer::handle(int event_id) {
	if (this->current_state != nullptr) {
		return this->current_state->handle(this, event_id);
	}
	return 0;
}





