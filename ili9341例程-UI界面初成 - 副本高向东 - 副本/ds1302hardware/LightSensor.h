#ifndef __LIGHT_SENSOR_H
#define __LIGHT_SENSOR_H

extern uint16_t Ls_value;

void LightSensor_Init(void);
	
uint16_t L_sensor_GetValue(void);

#endif
