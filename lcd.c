#include<lpc21xx.h>


#define lcd 0xf<<14

#define rs 1<<12

#define e 1<<13

void delay_ms(unsigned int ms)

{	T0PR=15000-1;//ASSIGN THE PRESCALE VALUE FOR MILLISEC

   	T0TCR=0X01;//ENABLE THE CONTRESS

	while(T0TC<ms);

	T0TCR=0X03;//RESET AND ENABLE

	T0TCR=0X00;//DISABLE THE ENABLE

}

void lcd_init(void);

void lcd_cmd(unsigned int);

void lcd_data(unsigned char);


void lcd_string(unsigned char*);

void lcd_float(float);

void lcd_integer(int);

void lcd_init(void)

{

	IODIR0|=lcd|rs|e;

	lcd_cmd(0x01);

	lcd_cmd(0x02);

	lcd_cmd(0x0c);
	lcd_cmd(0x28);
	lcd_cmd(0x80);

}

void lcd_cmd(unsigned int cmd)

{
	IOCLR0=lcd;
	IOSET0=(cmd&0xf0)<<10;
	IOCLR0=rs;
	IOSET0=e;
	delay_ms(2);
	IOCLR0=e;


	IOCLR0=lcd;
	IOSET0=(cmd&0x0f)<<14;
	IOCLR0=rs;
	IOSET0=e;
	delay_ms(2);
	IOCLR0=e;
}
void lcd_data(unsigned char d)
{

	IOCLR0=lcd;

	IOSET0=(d&0xf0)<<10;

	IOSET0=rs;

	IOSET0=e;

	delay_ms(2);

	IOCLR0=e;


	IOCLR0=lcd;

	IOSET0=(d&0x0f)<<14;

	IOSET0=rs;

	IOSET0=e;

	delay_ms(2);

	IOCLR0=e;  
}


void lcd_string(unsigned char*s)
{

	while(*s)  

	{

		lcd_data(*s++);

	}
}
 void lcd_integer(int n)

{

	unsigned char array[5];
	signed char i=0;

	 	if(n==0)

			lcd_data('0');

    	else
		{

		if(n<0)

		{

			lcd_data('-');

			n=-n;

		}
		}

	while(n>0)
	{

	array[i++]=n%10;

	n=n/10;

	}

	for(i=i-1;i>=0;i--)

	lcd_data(array[i]+48);

}

void lcd_float(float f)
{

	int x=f;
	lcd_data(((x/100))+48);

	lcd_data(((x/10)%10)+48);
	lcd_data((x%10)+48);
	x=f*100;

	lcd_data('.');

	lcd_data(((x/10)%10)+48);

	lcd_data((x%10)+48); 

}
		