#include<lpc21xx.h>
#include"header.h"

void uart0_init(unsigned int baud)
{

	PINSEL0|=0x5;

	U0LCR=0x83;

	switch(baud){	

		case 115200:U0DLL=32;	break;//PCLK=60MHz

		case 921600:U0DLL=4;	break;

		default:	U0DLL=32	;	

	}

	U0LCR=0x03;

}

void uart0_tx(unsigned char data)
{

	U0THR=data;

	while((U0LSR&(1<<5))==0);

}

unsigned char uart0_rx(void)
{

	while((U0LSR&0x1)==0);

	return U0RBR;

}
