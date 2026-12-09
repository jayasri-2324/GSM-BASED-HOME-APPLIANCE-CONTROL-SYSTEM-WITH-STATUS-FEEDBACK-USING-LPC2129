void sec_delay(unsigned int sec)

{

	T0PR=15000000-1;

	T0TCR=0X01;

	while(T0TC<sec);

	T0TCR=0X03;

	T0TCR=0X00;

}

void ms_delay(unsigned int ms)

{

	T0PR=15000-1;

	T0TCR=0X01;

	while(T0TC<ms);

	T0TCR=0X03;

	T0TCR=0X00;

}
