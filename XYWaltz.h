/*
  XYWaltz.h - defines, typedefs, and global variable declarations.
  A part of XYWaltz 2D movement creation library.
  Created by Piotr Karpiewski, Nov 2023.
*/

#ifndef XYWaltz_H
#define XYWaltz_H

#include <Arduino.h>


#define EVENT_ARRAY_SIZE 700
#define EVENT_ID_STAY  2
#define EVENT_ID_WALK  3

class XYWaltz {
	private:
		long    target_val1 = 0;
		long    target_val2 = 0;
		double  dval1 = (double)val1;     // current value of x in double and not int
		double  dval2 = (double)val2;     // current value of Y in double and not int
		unsigned int     caret_speed = 5;
		double  dstep1 = caret_speed;     // initial value of step X
		double  dstep2 = caret_speed;     // initial value of step Y
		int     story_length = 0;         // -1 - endless

	public:
        unsigned char  events[EVENT_ARRAY_SIZE];
        unsigned int   e_begin = 0, 
                       e_end = 0;
        unsigned char  etyp = 0;
        unsigned short stay = 0;
		short   val1 = 0xFF;              // current value of X   // warning: int is -32768..32767 on UNO!
		short   val2 = 0xFF;              // current value of Y
		short   finx, finy;               // x,y after the last planned event


	private:
	public:
		XYWaltz() { }
		void init();
		void set_target(int trg1, int trg2);
		void set_target(int trg1, int trg2, unsigned short caret_speed);
		void XYWaltz::displace(int disp_x, int disp_y, unsigned short caret_speed);
		int calculate_step();
		int tick();
	
		int add_walk(int x, int y, unsigned short caret_speed);
		int add_stay(unsigned short ticks);
		int get_next_event();

		int sign(int x);
		int next_test_mode_target();
};

#endif
