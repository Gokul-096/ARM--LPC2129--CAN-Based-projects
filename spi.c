#include <LPC21xx.h>												    
#include "header.h"
float Read_ADC_MCP3204(unsigned char channelNo)
{
  unsigned char hByte,lByte;
  unsigned int adcVal=0;
  //select/activate chip 
  IOCLR0=1<<7;
  SPI0(0x06);
  hByte = SPI0(channelNo<<6);
  lByte = SPI0(0x00);
	IOSET0=1<<7;
  adcVal=((hByte&0x0f)<<8)|lByte;
  return ((adcVal*5.0)/4096);
}
void Init_SPI0(void)
{
	PINSEL0 |=0X00001500;
    S0SPCCR  = 150;
	S0SPCR  = (1<<5|0x18); 
	IODIR0 |= 1<<7;
}
unsigned char SPI0(unsigned char data)
{
   S0SPDR = data;  
   while(((S0SPSR>>7)&1)==0); 
   return S0SPDR;     
}
