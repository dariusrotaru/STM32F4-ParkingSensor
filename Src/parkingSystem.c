#include "parkingSystem.h"

#define DIST_NO_ECHO			0xFFFFU
#define DIST_MAX				150U

#define DIST_SAFE_HI			100U
#define DIST_SAFE_LO			50U

#define DIST_CAUTION_HI			50U
#define DIST_CAUTION_LO			25U

#define DIST_WARN_HI			25U
#define DIST_WARN_LO			15U

#define DIST_STOP				5U


typedef enum {
	PARK_NO_ECHO = 0,
	PARK_SAFE,
	PARK_CAUTION,
	PARK_WARN,
	PARK_STOP
}ParkState;

void ParkingUpdate(uint32_t distance){
	static ParkState state = PARK_NO_ECHO;
	static uint8_t tick = 0;
	if(distance == DIST_NO_ECHO || distance > DIST_MAX){
		state = PARK_NO_ECHO;
	} else if (distance > DIST_SAFE_LO){
		state = PARK_SAFE;
	} else if (distance > DIST_CAUTION_LO){
		state = PARK_CAUTION;
	} else if (distance > DIST_WARN_LO){
		state = PARK_WARN;
	} else {
		state = PARK_STOP;
	}
	tick++;

	switch(state){
		case PARK_NO_ECHO:
			AllLedsOff();
			Buzzer_Reset();
			break;
		case PARK_SAFE:
			Buzzer_Reset();
			GPIOB_YLED_Reset();
			GPIOB_RLED_Reset();

			if((tick % 4)==0){
				static uint8_t gOn = 0;
				if(gOn) GPIOB_GLED_Reset();
				else	GPIOB_GLED_Set();
				gOn ^= 1;
			}
			break;
		case PARK_CAUTION:
			GPIOB_GLED_Reset();
			GPIOB_RLED_Reset();

			if((tick%2) == 0){
				static uint8_t yOn = 0;
				if(yOn){
					GPIOB_YLED_Reset();
					Buzzer_Reset();
				} else {
					GPIOB_YLED_Set();
					Buzzer_Set();
				}
				yOn ^=1;
			}
			break;
		case PARK_WARN:
			GPIOB_GLED_Reset();
			GPIOB_YLED_Reset();
			{
				static uint8_t rOn = 0;
				if(rOn){
					GPIOB_RLED_Reset();
					Buzzer_Reset();
				} else {
					GPIOB_RLED_Set();
					Buzzer_Set();
				}
				rOn ^= 1;
			}
			break;
		case PARK_STOP:
			GPIOB_GLED_Reset();
			GPIOB_YLED_Reset();
			GPIOB_RLED_Set();
			Buzzer_PopOff();
			break;
	}
}
