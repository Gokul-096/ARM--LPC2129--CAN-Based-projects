#ifndef __HEADER_H_
#define __HEADER_H_

typedef struct CAN2


{

	unsigned int id;

	unsigned int rtr;

	unsigned int dlc;

	unsigned int byteA;

	unsigned int byteB;

}CAN2_MSG;

//CAN defination
void can2_init(void);
void can2_tx(CAN2_MSG);
void can2_rx(CAN2_MSG *);

//LCD defination
void lcd_init(void);
void lcd_cmd(unsigned int);
void lcd_data(unsigned char);
void lcd_string(unsigned char *);
void lcd_integer(int);
void lcd_float(float);
void delay_ms(unsigned int);

//UART defination
void uart0_init(unsigned int);
void uart0_tx(unsigned char);
unsigned char uart0_rx(void);







#endif	

