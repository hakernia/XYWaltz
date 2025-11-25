/*
  XYWaltz.cpp - object definition.
  A part of XYWaltz 2D movement creation library.
  Created by Piotr Karpiewski, Nov 2023.
*/

#include "XYWaltz.h"

	void XYWaltz::init() {
	}

    void XYWaltz::set_target(int trg1, int trg2) {
    
        target_val1 = trg1;
        target_val2 = trg2;
	    
        // set step so that both arrive the target at the same time
        // if distance1 > distance2 then step2 must be < speed ( = dist2/dist1 )
        // and vice versa.
        if(abs((double)target_val1 - this->dval1) > abs((double)target_val2 - this->dval2)) {
            this->dstep1 = ((double)target_val1 - this->dval1) / abs((double)target_val1 - this->dval1) * (double)this->caret_speed;
            this->dstep2 = ((double)target_val2 - this->dval2) / abs((double)target_val1 - this->dval1) * (double)this->caret_speed;
        }
        else
        if(abs((double)target_val2 - this->dval2) > 0) {
            dstep1 = ((double)target_val1 - this->dval1) / abs((double)target_val2 - this->dval2) * (double)this->caret_speed;
            dstep2 = ((double)target_val2 - this->dval2) / abs((double)target_val2 - this->dval2) * (double)this->caret_speed;
        }
        else {
            this->dstep1 = 0;
            this->dstep2 = 0;
        }
    }

    void XYWaltz::set_target(int trg1, int trg2, unsigned short caret_speed) {
		this->caret_speed = caret_speed;
		this->set_target(trg1, trg2);
	}

    void XYWaltz::displace(int disp_x, int disp_y, unsigned short caret_speed) {
		this->caret_speed = caret_speed;
		this->dval1 = disp_x;
		this->dval2 = disp_y;
		this->set_target(this->target_val1, this->target_val2);
	}

    int XYWaltz::calculate_step() {
		
        if(abs(this->dval1 - this->target_val1) > this->caret_speed + 1) { // pion
            this->dval1 += this->dstep1;
            this->val1 = (short) (this->dval1);
        }
        else {
            this->val1 = this->target_val1;
        }
    
        if(abs(this->dval2 - this->target_val2) > this->caret_speed + 1) { // poziom
            this->dval2 += this->dstep2;
            this->val2 = (short) (this->dval2);
        }
        else {
            this->val2 = this->target_val2;
        }
		
		//send_data(this->val1, this->val2);
    
        return (this->val1 == this->target_val1 && this->val2 == this->target_val2);  // TRUE = target reached;
    }

	int XYWaltz::tick() {
		int state = 0;
		if(calculate_step() && stay == 0)
			state = get_next_event(); // 1,2,3 - switch to event
		else {
			state = -1;      // -1 keeps running
			if(stay > 0) {
				stay--;
				state = -2;  // -2 keeps standing
			}
		}
		return state; // 0 no more events
	}

    int XYWaltz::add_walk(int x, int y, unsigned short caret_speed) {
		
        if(7 >= EVENT_ARRAY_SIZE - e_end)
            return false;

        *(unsigned char*)&events[e_end] = EVENT_ID_WALK;
        e_end++;
        *(int*)&events[e_end] = x;
        e_end += sizeof(x);
        *(int*)&events[e_end] = y;
        e_end += sizeof(y);
        *(unsigned short*)&events[e_end] = caret_speed;
        e_end += sizeof(caret_speed);

		finx = x;
		finy = y;
        return true;
    }

    int XYWaltz::add_stay(unsigned short ticks) {
        if(3 >= EVENT_ARRAY_SIZE - e_end)
            return false;
        *(unsigned char*)&events[e_end] = EVENT_ID_STAY;
        e_end++;
        *(unsigned short*)&events[e_end] = ticks;
        e_end += sizeof(ticks);
    
        return true;
    }

    int XYWaltz::get_next_event() {
        int x,y;
		unsigned short s;
        etyp = *(unsigned char*)&events[e_begin];
        unsigned int e_len = 0;
    
        switch (etyp) {     
            case EVENT_ID_WALK:
                x = *(int*)&events[e_begin+1];
                y = *(int*)&events[e_begin+3];
                s = *(unsigned short*)&events[e_begin+5];
                this->set_target(x, y, s);
                e_len = 7;
            break;
        
            case EVENT_ID_STAY:
                this->stay = *(unsigned short*)&events[e_begin+1];
                e_len = 3;
            break;
        
          //  case INTERRUPT:
            default:
            break;      
        }
		if(e_len > 0) {
			memmove(&events[0], &events[e_begin + e_len], EVENT_ARRAY_SIZE - e_len);
			memset(&events[EVENT_ARRAY_SIZE - e_len], 0, e_len);
			e_end -= e_len;
		}
		return etyp;  // 0 - no more events at the moment
    }
    


    int XYWaltz::sign(int x) {
      if(x > 0)  return 1;
      return -1;
    }

    int XYWaltz::next_test_mode_target() {
        static int arrived = 0;  // 0 - cross, 1 - V or H
    
        if(abs(this->target_val1) != 32767)
            this->target_val1 = -sign(this->target_val1) * 32767;
        if(abs(this->target_val2) != 32767)
            this->target_val2 = -sign(this->target_val2) * 32767;
    
        if(arrived) {
            // arrived V or H, next go across
            // now change both X and Y
            this->target_val1 = -this->target_val1;
            this->target_val2 = -this->target_val2;
            arrived = 0;
        }
        else
        {
            // arrived cross, next go V or H
            if(this->target_val1 == this->target_val2)
                // now change just Y
                this->target_val2 = -this->target_val2;
            else
                // now change just X
                this->target_val1 = -this->target_val1;
            arrived = 1;
        }
    }
