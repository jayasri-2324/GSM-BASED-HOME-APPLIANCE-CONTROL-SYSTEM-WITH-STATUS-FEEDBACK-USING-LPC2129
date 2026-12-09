#include<lpc21xx.h>

#include"uart.h"

#include"lcd_driver.h"

#include<string.h>

#define led1 1<<17

#define led2 1<<18

#define m1 1<<19

#define m2 1<<20

#define b 1<<27



void my_isr(void) __irq

{
	IOSET0=led1|led2|b;

	IOCLR0=m1|m2;

	lcd_command(0x01);

	ms_delay(5);

  	lcd_command(0x80);

  	lcd_str("light1 : off");

	lcd_command(0xc0);

	lcd_str("light2 : off");

	lcd_command(0x94);

	lcd_str("fan : off");

	lcd_command(0xd4);

	lcd_str("buzzer : off");



	ms_delay(200);

	EXTINT=1<<0;

	VICVectAddr=0;
}


int main()

{

    char s[100];

    int i = 0;

	PINSEL1|=(1<<0);

	PINSEL1&=~(1<<1);

	IODIR0|=led1|led2|m1|m2|b;

	IOSET0=led1|led2|b;

   
    uart_config();

    lcd_init();

   
	lcd_command(0x01);

	lcd_command(0x80);

	lcd_str("GSM Based Home");

	lcd_command(0xc0);

	lcd_str("Appliance Control");

	lcd_command(0x94);

	lcd_str("System");

	ms_delay(2000);



	// lcd configuration

  	lcd_command(0x01);

  	lcd_command(0x80);

  	lcd_str("light1 : off");

	lcd_command(0xc0);

	lcd_str("light2 : off");

	lcd_command(0x94);

	lcd_str("fan : off");

	lcd_command(0xd4);

	lcd_str("buzzer : off");



	VICIntSelect=0;

	VICVectCntl0=(1<<5)|14;

	VICVectAddr0=(unsigned long)my_isr;

	EXTMODE=1<<0;

	EXTPOLAR=0;

	VICIntEnable=1<<14;

    // gsm configuration

    uart_str("AT\r\n");

    ms_delay(2000);

    uart_str("AT+CMGF=1\r\n");

    ms_delay(2000);

    // 1. Set CNMI BEFORE sending the startup SMS

    uart_str("AT+CNMI=2,2,0,0,0\r\n");

    ms_delay(2000);


    uart_str("AT+CMGS=\"+919363545844\"\r\n");

    ms_delay(2000);

    uart_str("Gsm Is Ready To receive the commands:");

    ms_delay(2000);

    uart_tx(0x1A);

    // 2. Wait 5 seconds for SMS transmission & "+CMGS / OK" to finish

    ms_delay(5000);

    // 3. Flush leftover bytes from UART0 FIFO before listening

    while(U0LSR & 0x01)

    {

        volatile unsigned char dummy = U0RBR;

    }

    while(1)

    {

        // Skip the line before the SMS header

        while(uart_rx() != '\n');

        // Skip the +CMT header

        while(uart_rx() != '\n');

        // Read the actual SMS body

        i = 0;

        while(i < 49)

        {

            s[i] = uart_rx();

            if(s[i] == '\n')

                break;		 

            if(s[i] != '\r')

                i++;

        }
							 
        s[i] = '\0';
							 
		if((strcmp(s,"light1on"))==0)

		{

			IOCLR0=led1;

			lcd_command(0x80);

			lcd_str("                ");

			lcd_command(0x80);

			lcd_str("light1 : on");

		}

		else if((strcmp(s,"light1off"))==0)

		{

			IOSET0=led1;

			lcd_command(0x80);

			lcd_str("                ");

			lcd_command(0x80);

			lcd_str("light1 : off");

		}

		else if((strcmp(s,"light2on"))==0)

		{

			IOCLR0=led2;

			lcd_command(0xc0);

			lcd_str("                ");

			lcd_command(0xc0);

			lcd_str("light2 : on");

		}

		else if((strcmp(s,"light2off"))==0)

		{

			IOSET0=led2;

			lcd_command(0xc0);

			lcd_str("                ");

			lcd_command(0xc0);

			lcd_str("light2 : off");

		}

		else if((strcmp(s,"fanon")==0))

		{

			IOSET0=m2;

			IOCLR0=m1;

			lcd_command(0x94);

			lcd_str("                 ");

			lcd_command(0x94);

			lcd_str("fan : on");

		}

		else if((strcmp(s,"fanoff")==0))

		{

			IOSET0=m1|m2;

			lcd_command(0x94);

			lcd_str("                ");

			lcd_command(0x94);

			lcd_str("fan : off");

		}

		else if((strcmp(s,"buzzeron")==0))

		{

			IOCLR0=b;// active high buzzer

			lcd_command(0xd4);

			lcd_str("                ");

			lcd_command(0xd4);

			lcd_str("buzzer : on");

		}

		else if((strcmp(s,"buzzeroff")==0))

		{

			IOSET0=b;//active high buzzer

			lcd_command(0xd4);

			lcd_str("                ");

			lcd_command(0xd4);

			lcd_str("buzzer : off");

		}

		else

		{

			uart_str("at+cmgs=\"+917904779951\"\r\n");

			ms_delay(2000);

			uart_str("Invalid Command is received:");

			ms_delay(2000);

			uart_tx(0x1a);

			ms_delay(5000);
	
			while(U0LSR & 0x01)

			{

				volatile unsigned char dummy = U0RBR;
			   		
			}
		}
   }

}


