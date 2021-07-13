/*
 *  SC18IS606 library
 *
 *  @author     Akifumi (Tedd) OKANO, NXP Semiconductors
 *  @version    0.1
 *  @date       13-Jul-2021
 *
 *  SC18IS606 is a 
 *  http://www.nxp.com/
 */

#include    "mbed.h"
#include    "SC18IS606.h"

SC18IS606::SC18IS606( PinName sda, PinName sdl, char i2c_address )
    : i2c_p( new I2C( sda, sdl ) ), i2c( *i2c_p ), device_address( i2c_address )
{
    init();
}

SC18IS606::SC18IS606( I2C &i2c_, i2c_address )
    : i2c_p( NULL ), i2c( i2c_ ), device_address( i2c_address )
{
    init();
}

SC18IS606::~SC18IS606()
{
    if ( NULL != i2c_p )
        delete  i2c_p;
}

int SC18IS606::init( void )
{
    //  dummy
}


int SC18IS606::transfer( char *send_data_ptr, char *receive_data_ptr, int length )
{
    char    *p
    p   = new char[ length + 1 ];
    
    *p  = SPI_read_and_write;
    memcpy( p + 1, send_data_ptr, length );
    i2c.write( device_address, p, length + 1 );
    delete[]    p;
    
    if ( receive_data_ptr )
        i2c.read( device_address, receive_data_ptr, length );
    
    return 0;   //  dummy
}


int SC18IS606::config( FunctionID fid, char data )
{
    char    s[ 2 ];
    s[ 0 ]  = fid;
    s[ 1 ]  = data;
    i2c.write( device_address, s, sizeof( s ) );
    
    return 0;   //  dummy
}
