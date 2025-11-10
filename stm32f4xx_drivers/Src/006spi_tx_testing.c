/*
 * 006spi_tx_testing.c
 *
 *  Created on: Aug 29, 2025
 *      Author: АРТЁМ
 */

#include<string.h>
#include "stm32f446xx.h"

/*
 * PE5 --> SPI4_MISO
 * PE6 --> SPI4_MOSI
 * PE2 -> SPI4_SCLK
 * PE4 --> SPI4_NSS
 * ALT function mode : 5
 */

void SPI4_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOE;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&SPIPins);

	//MISO
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	//GPIO_Init(&SPIPins);


	//NSS
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_4;
	//GPIO_Init(&SPIPins);


}

void SPI4_Inits(void)
{

	SPI_Handle_t SPI4handle;

	SPI4handle.pSPIx = SPI4;
	SPI4handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI4handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI4handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;//generates sclk of 8MHz
	SPI4handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI4handle.SPIConfig.SPI_CPOL = SPI_CPOL_HIGH;
	SPI4handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI4handle.SPIConfig.SPI_SSM = SPI_SSM_EN; //software slave management enabled for NSS pin

	SPI_Init(&SPI4handle);
}

int main(void)
{
	char user_data[] = "Hello world";

	//this function is used to initialize the GPIO pins to behave as SPI4 pins
	SPI4_GPIOInits();

	//This function is used to initialize the SPI4 peripheral parameters
	SPI4_Inits();

	//this makes NSS signal internally high and avoids MODF error
	SPI_SSIConfig(SPI4,ENABLE);

	//enable the SPI4 peripheral
	SPI_PeripheralControl(SPI4,ENABLE);

	//to send data
	SPI_SendData(SPI4,(uint8_t*)user_data,strlen(user_data));

	//lets confirm SPI is not busy
	while( SPI_GetFlagStatus(SPI4,SPI_BUSY_FLAG) );

	//Disable the SPI4 peripheral
	SPI_PeripheralControl(SPI4,DISABLE);

	while(1);

	return 0;

}
