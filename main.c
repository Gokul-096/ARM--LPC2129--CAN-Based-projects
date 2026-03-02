#include<lpc21xx.h>
typedef struct CAN2
{
	unsigned int id;
	unsigned int rtr;
	unsigned int dlc;
	unsigned int byteA;
	unsigned int byteB;
}CAN2_MSG;
void can2_rx(CAN2_MSG *);
void can2_init(void);
void uart0_init(unsigned int);
int main()
{	
    //float i;
	CAN2_MSG n1;
	IODIR0|=1<<7|1<<6;
	IOCLR0=1<<7;
	IOCLR0=1<<6;
	can2_init();
	//lcd_init();
	uart0_init(115200);
	//lcd_string("TEMPERATURE");
	while(1)
	{		
		can2_rx(&n1);

		if(n1.id==0x000001AF)
		{
		IOCLR0=1<<6;
		IOCLR0=1<<7;
		}
	   else if(n1.id==0x000001A0)
		{
		IOSET0=1<<6;
		IOSET0=1<<7;
		
		} 

	}
}
void can2_init(void)
{
	PINSEL1|=0x00014000;//P0.23-->TD2 & P0.24-->RD2
	VPBDIV=1; //PCLK=60MHz
	C2MOD=0x1; //CAN1 into Reset  Mode 
	AFMR=0x2; //accept all receiving messages(data/remote)
	C2BTR=0x001C001D; //B125Kbps @ PLCK=60MHz
	C2MOD=0x0; //CAN1 into Normal Mode
}
void can2_rx(CAN2_MSG *m1)
{
	while((C2GSR&0x1)==0);
	m1->id=C2RID;
	m1->dlc=(C2RFS>>16)&0xF;
	m1->rtr=(C2RFS>>30)&0x1;
	if(m1->rtr==0)
	{ //if data frame
		m1->byteA=C2RDA;
		m1->byteB=C2RDB;
	}
	C2CMR=(1<<2);//free receiver buffer(imp)
}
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

