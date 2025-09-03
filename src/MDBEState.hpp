

#ifndef MDBE_STATE_H
#define MDBE_STATE_H

class MDBEState;
class MDBENullState;
class MDBEMoveState;

#include "MDBExplorer.hpp"

class MDBEState {
public:
	virtual void draw(MDBExplorer* mdbe) = 0;
	virtual int handle(MDBExplorer* mdbe, int event_id) = 0;
	virtual ~MDBEState() = default;
};

class MDBENullState: public MDBEState {
	virtual void draw(MDBExplorer* mdbe) override;
	virtual int handle(MDBExplorer* mdbe, int event_id) override;
};

class MDBEMoveState: public MDBEState {
public:
	int startx;
	int starty;
	int mousex;
	int mousey;
	MDBEMoveState(int startx, int starty);
	virtual void draw(MDBExplorer* mdbe) override;
	virtual int handle(MDBExplorer* mdbe, int event_id) override;
};

#endif

