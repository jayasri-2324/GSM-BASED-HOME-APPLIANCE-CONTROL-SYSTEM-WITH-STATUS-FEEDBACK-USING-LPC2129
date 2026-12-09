#include<LPC21XX.H>

#include"delay.h"

#define lcd_d 0xf<<21

#define rs 1<<12

#define E 1<<13

void lcd_init(void);

void lcd_command(unsigned char);

void lcd_data(unsigned char);

void lcd_str(unsigned char*);

void lcd_int(int);

void lcd_float(float);


void lcd_init(void)

{

	PINSEL0|=0;

	IODIR0|=lcd_d|rs|E;

	lcd_command(0x01);

	lcd_command(0x02);

	lcd_command(0x0c);

	lcd_command(0x28);

	

}

void lcd_command(unsigned char cmd)

{

	IOCLR0=lcd_d;

	IOSET0=(cmd&0xf0)<<17;

	IOCLR0=rs;

	IOSET0=E;

	ms_delay(2);

	IOCLR0=E;

	
	
	IOCLR0=lcd_d;

	IOSET0=(cmd&0x0f)<<21;

	IOCLR0=rs;

	IOSET0=E;

	ms_delay(2);

	IOCLR0=E;


}			 	

void lcd_data(unsigned char d)

{

	IOCLR0=lcd_d;

	IOSET0=(d&0xf0)<<17;

	IOSET0=rs;

	IOSET0=E;

	ms_delay(2);

	IOCLR0=E;



    IOCLR0=lcd_d;

	IOSET0=(d&0x0f)<<21;

	IOSET0=rs;

	IOSET0=E;

	ms_delay(2);

	IOCLR0=E;

}

void lcd_str(unsigned char*s)

{

    unsigned char i;

	for(i=0;s[i];i++)

	{

		lcd_data(s[i]);

	}

}

void lcd_int(int n)

{

	unsigned char arr[10];

	int i=0;

	if(n==0)

	{

		lcd_data('0');

	}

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

		arr[i++]=n%10;

		n=n/10;

	}

	for(--i;i>=0;i--)

	{

		lcd_data(arr[i]+48);

	}

}

void lcd_float(float f)

{

	int temp;

	if(f<0)

	{

		lcd_data('-');

		f=-f;

	}

	else

	{

		temp=f;

		lcd_int(temp);

		lcd_data('.');

		temp=(f-temp)*1000;

		lcd_int(temp);

	}

}





