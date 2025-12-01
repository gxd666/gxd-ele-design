#ifndef __ALARM_H
#define __ALARM_H	

extern uint8_t alarm[5][5];

void alarm_set(u8 day,u8 hour,u8 min,u8 second,u8 which);
void alarm_check(void);

void alarm_open(u8 which);
void alarm_close(u8 which);
void add_chorn(u8 hour,u8 min,u8 second);

void alarm_up(u8 mode);

#endif

