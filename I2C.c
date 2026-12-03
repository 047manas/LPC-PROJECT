#include "I2C.h"

void I2C_init(void)
{

    // default I2C0 is powered 

    // PCLK also we go default with 1MHz

    // configuring p0.27 and .28 for SDA0 and SCL0
    LPC_PINCON->PINSEL1 |= SDA0;
    LPC_PINCON->PINSEL1 |= SCL0;

    // went through sensor datasheet so best is go with 100kHz so for that 
    // divide with 10 in PCLK so we get it and 10 can be splited as 5 + 5 for CLL and CLH

    I2C0->I2SCLL = CLL;
    I2C0->I2SCLH = CLH;

    // enabling I2C interface 

    I2C0->I2CONSET = I2C0_EN;

}

uint8_t I2C_start(void)
{
    uint8_t start_status;
    // setting start bit 
    I2C0->I2CONSET = I2C0_Start_Bit;

    // clearing interupt flag to load start in the register and give latest status 
    I2C0->I2CONCLR = I2C0_INTR;

    // checking is the start bit set or not using the flag
    while((I2C0->I2CONSET & I2C0_INTR) == 0);

    // check is start condition transmitted

    if(I2C0->I2STAT == start_sent || I2C0->I2STAT == rep_start_sent)
    {

        start_status = 1;

    }
    else
    {

        start_status = 0;
        // clearing status flag as failer is going to retry again 
        I2C0->I2CONCLR = I2C0_INTR;

    }

    // clearing start
    I2C0->I2CONCLR = I2C0_Start_Bit;

    return start_status;

}

void I2C_stop(void)
{

    // Transmit STOP bit 4 in I2CONSET
    I2C0->I2CONSET = I2C0_Stop_Bit;

    I2C0->I2CONCLR = I2C0_INTR;

    // wait for stop condition to be transmitted
    while((I2C0->I2CONSET & I2C0_Stop_Bit) != 0);
    
    
}

uint8_t I2C_write(uint8_t input_data)
{

    I2C0->I2DAT = input_data;

    I2C0->I2CONCLR = I2C0_INTR;

    // wait for data condition to be transmitted
    while((I2C0->I2CONSET & I2C0_INTR) == 0);

    return I2C0->I2STAT; 
    
}

uint8_t I2C_read(uint8_t ack, uint8_t* data)
{

    if(ack == 1) // setting ack flag base on the user input
    {
        I2C0->I2CONSET = AA;
    }
    else
    {
        I2C0->I2CONCLR = AA;
    }

    I2C0->I2CONCLR = I2C0_INTR; // clearing interupt flag to set AA 

    while((I2C0->I2CONSET & I2C0_INTR) == 0); // waiting to interupt set 

    *data = I2C0->I2DAT; // reading data passed in DAT register

    return I2C0->I2STAT; //returning status of operation 

}

uint8_t I2C_read_reg(uint8_t device_ID, uint8_t register_address, uint8_t* output_byte)
{
    uint8_t read_status = 0;
    if(I2C_start() == 0)
    {
        I2C_stop();
        return read_status;
    }
    
    if(I2C_write(device_ID << 1) != address_write_sent)
    {
        I2C_stop();
        return read_status;
    }

    if(I2C_write(register_address) != data_sent)
    {
        I2C_stop();
        return read_status;
    }

    if(I2C_start() == 0)
    {
        I2C_stop();
        return read_status;
    }

    if(I2C_write(((device_ID << 1) | 1)) != address_read_sent)
    {
        I2C_stop();
        return read_status;
    }
    
    if(I2C_read(0, output_byte) == data_read_NACK)
    {
        I2C_stop();
        read_status = 1;
    }
    else
    {
        I2C_stop();
        return read_status;
    }


    return read_status;
}
