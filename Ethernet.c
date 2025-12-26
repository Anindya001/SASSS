#include <Ethernet.h>
#include <stdint.h>
/* Global Variables */
static uint32_t WIZNET_CHIP_BASE[10] = {0x60000000, 0x60010000,0x60008000, 0x60018000,0x60004000, 0x60014000,0x6000C000,0x6001C000,0x68000000,0x6C000000};
static uint16_t sock_io_mode[10] = {0,};
static uint16_t sock_is_sending[10] = {0,};
static uint16_t sock_remained_size[10][_WIZCHIP_SOCK_NUM_] = {{0,}};
static uint8_t sock_pack_info[10][_WIZCHIP_SOCK_NUM_] = { { 0 } };
static uint8_t sock_remained_byte[10][_WIZCHIP_SOCK_NUM_] = {{0}};


/*********************************************************************************
*               SourceIP setup function
*
* Description : SourceIP setup function
* Arguments   : module  - Ethernet module number (1 to  10)
				sipr - Pointer having the value for setting up the Source IP
* Returns     : 0 - Invalid Module number
				1 - Source IP has been set
********************************************************************************/
uint8_t Eth_set_sourceIP(uint8_t module, uint8_t *sipr)
{
	uint16_t *SourceIP_Ptr,function_status;
	SourceIP_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x18)*2);

	if((module < 1U) || (module > 10U))
	{
		function_status = 0U;
	}
	else
	{
		*SourceIP_Ptr = (((uint16_t)((sipr)[0])) << 8) + (((uint16_t)((sipr)[1])) & 0x00FF);
		SourceIP_Ptr = SourceIP_Ptr + 2;
		*SourceIP_Ptr = (((uint16_t)((sipr)[2])) << 8) + (((uint16_t)((sipr)[3])) & 0x00FF);

		function_status = 1U;
	}

	return function_status;

}

/*********************************************************************************
*               DestinationIP setup function
*
* Description : DestinationIP setup function
* Arguments   : module  - Ethernet module number (1 to  10)
				sipr - Pointer having the value for setting up the Source IP
* Returns     : 0 - Invalid Module number
				1 - Source IP has been set
********************************************************************************/

uint8_t Eth_set_DestinationIP(uint8_t module, uint8_t sn,  uint8_t *dipr)
{
	uint16_t *DestinationIP_Ptr,function_status;
	DestinationIP_Ptr  =  (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn + 0x14) * 2);

	if((module < 1U) || (module > 10U) || ( sn > 7U) )
	{
		function_status = 0U;
	}
	else
	{
		*DestinationIP_Ptr = (((uint16_t)((dipr)[0])) << 8) + (((uint16_t)((dipr)[1])) & 0x00FF);
		DestinationIP_Ptr  =  (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn + 0x16) * 2);
		*DestinationIP_Ptr = (((uint16_t)((dipr)[2])) << 8) + (((uint16_t)((dipr)[3])) & 0x00FF);

		function_status = 1U;
	}

	return function_status;

}

/*********************************************************************************
*               DestinationIP setup function
*
* Description : DestinationIP setup function
* Arguments   : module  - Ethernet module number (1 to  10)
				sipr - Pointer having the value for setting up the Source IP
* Returns     : 0 - Invalid Module number
				1 - Source IP has been set
********************************************************************************/
uint8_t Eth_set_DestinationPort(uint8_t module, uint8_t sn,  uint16_t port)
{
	uint8_t function_status;
    uint16_t *DestPort_Reg_Ptr;

    DestPort_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x12) * 2);
		if((module < 1U) || (module > 10U) || ( sn > 7U) )
	    {
			 function_status=(uint8_t)0;
		}
		else
		{
			*DestPort_Reg_Ptr = port;
			 function_status=(uint8_t)1;
		}

	   return function_status;

}

/*****************************************************************************************
*               TCP retransmission parameters setup function
*
* Description : TCP retransmission time setup function.
*
* Arguments   : module  - Ethernet module number (1 to 10)
				Time_Interval - Time between successive retransmissions in microsec
				count -	Number of times retransmission is made.
* Returns     : 0 - Invalid Module number
				1 - TCP retransmission parameter has been set
*****************************************************************************************/
uint8_t Eth_set_retry_param(uint8_t module, uint16_t Time_Interval, uint8_t count)
{
	uint16_t *Retry_Time_Ptr,function_status;
	Retry_Time_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + _RTR_*2);

	if((module < 1U) || (module > 10U))
    {
	   function_status = 0U;
	}
		else
		{
			*Retry_Time_Ptr = Time_Interval;
			Retry_Time_Ptr = Retry_Time_Ptr + 2;
			*Retry_Time_Ptr = count;
			function_status = 1U;
		}

		return function_status;

}

/*****************************************************************************************
*               Memory Type Register setup function
*
* Description :  Memory Type Register setup function.
*
* Arguments   : module  - Ethernet module number (1 to 10)
				mtype   - Memory Type Register Value
* Returns     : 0 - Invalid Module number
				1 - Register has been set
*****************************************************************************************/
uint16_t Eth_setMTYPER(uint16_t module, uint16_t mtype)
{
   uint16_t *mtype_Ptr,function_status;
	mtype_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x30)*2);

	if((module < 1U) || (module > 10U))
	{
		function_status = 0U;
	}
	else
	{
		*mtype_Ptr = mtype;
		 function_status = 1U;
	}

	return function_status;

}

/*********************************************************************************
*               MAC Address setup function
*
* Description : MAC Address setup function
* Arguments   : module  - Ethernet module number (1 to 10)
				addr_array - Pointer having the value for setting up the MAC address
* Returns     : 0 - Invalid Module number
				1 - MAC address has been set
*********************************************************************************/
uint8_t Eth_set_MACaddress(uint8_t module, uint8_t *mac_addr)
{
	uint16_t *MAC_Ptr,function_status;
	MAC_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + SHAR*2);

	if((module < 1U) || (module > 10U))
	{
		function_status = 0U;
	}
	else
	{
		*MAC_Ptr = (((uint16_t)((mac_addr)[0])) << 8) + (((uint16_t)((mac_addr)[1])) & 0x00FF);
		MAC_Ptr = MAC_Ptr + 2;
		*MAC_Ptr = (((uint16_t)((mac_addr)[2])) << 8) + (((uint16_t)((mac_addr)[3])) & 0x00FF);
		MAC_Ptr = MAC_Ptr + 2;
		*MAC_Ptr = (((uint16_t)((mac_addr)[4])) << 8) + (((uint16_t)((mac_addr)[5])) & 0x00FF);

		function_status = 1U;
	}

	return function_status;
}



/*********************************************************************************
*               SubnetMask setup function
*
* Description : SubnetMask address setup function
* Arguments   : Module_No  - Ethernet module number (1 to 10)
				addr_array - Pointer having the value for setting up the Subnet mask
* Returns     :  0 - Invalid Module number
				 1 - Subnet mask has been set
* *********************************************************************************/
uint8_t Eth_set_subnetmask(uint8_t module, uint8_t *addr_array)
{
	uint16_t *Subnetmask_Ptr,function_status;
	Subnetmask_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + SUBR*2);

    if((module < 1U) || (module > 10U))
	{
	    function_status = 0U;
    }
	else
	{
		*Subnetmask_Ptr = (((uint16_t)((addr_array)[0])) << 8) + (((uint16_t)((addr_array)[1])) & 0x00FF);
		Subnetmask_Ptr = Subnetmask_Ptr + 2;
		*Subnetmask_Ptr = (((uint16_t)((addr_array)[2])) << 8) + (((uint16_t)((addr_array)[3])) & 0x00FF);
		function_status = 1U;
	}

	return function_status;

}


/*********************************************************************************
*               Gateway Address setup function
*
* Description : Gateway Address setup function
* Arguments   :	Module_No  - Ethernet module number (1 to 10)
				addr_array - Pointer having the value for setting up the gateway IP
* Returns     : 0 - Invalid Module number
				1 - Gateway address has been set
**********************************************************************************/
uint8_t  Eth_set_gateway(uint8_t module, uint8_t *addr_array)
{
	uint16_t *Gateway_Ptr,function_status;
	Gateway_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + GAR*2);

    if((module < 1U) || (module > 10U))
	{
	    function_status = 0U;
    }
	else
	{
	   *Gateway_Ptr = (((uint16_t)((addr_array)[0])) << 8) + (((uint16_t)((addr_array)[1])) & 0x00FF);
	   Gateway_Ptr = Gateway_Ptr + 2;
	   *Gateway_Ptr = (((uint16_t)((addr_array)[2])) << 8) + (((uint16_t)((addr_array)[3])) & 0x00FF);
	   function_status = 1U;
	}

	return function_status;

}

/*********************************************************************************
*               Mode Register setup function
*
* Description : Mode Register for a particular socket setup function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
				mode    -  Mode Register Value to be setup
* Returns     : 0 - Invalid Module/ Socket number
				1 - Mode  has been set
********************************************************************************/
uint8_t  Eth_Sock_setMR(uint8_t module, uint8_t sn, uint16_t mode )
{
	uint8_t function_status;
	uint16_t *Mode_Reg_Ptr;

	Mode_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn + 0x00) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 function_status=(uint8_t)0;
	}
	else
	{
		*Mode_Reg_Ptr = mode;
		 function_status=(uint8_t)1;
	}

   return function_status;
}

/*********************************************************************************
*               Port Register setup function
*
* Description : Port number for a particular socket setup function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
				Port    -  Port Number Register Value to be setup
* Returns     : 0 - Invalid Module/ Socket number
				1 - Port  has been set
********************************************************************************/

uint8_t  Eth_Sock_setPort(uint8_t module, uint8_t sn, uint16_t port )
{
	uint8_t function_status;
	uint16_t *Port_Reg_Ptr;

	Port_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x0A) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 function_status=(uint8_t)0;
	}
	else
	{
		*Port_Reg_Ptr = port;
		 function_status=(uint8_t)1;
	}

   return function_status;
}

/*********************************************************************************
*               Command Register setup function
*
* Description : Command Register for a particular socket setup function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
				cr    -  Command Register Value to be setup
* Returns     : 0 - Invalid Module/ Socket number
				1 - Command  has been set
********************************************************************************/
uint8_t  Eth_Sock_setCommandReg(uint8_t module, uint8_t sn, uint16_t cr )
{
	uint8_t function_status;
	uint16_t *command_Reg_Ptr;

	command_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x02) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 function_status=(uint8_t)0;
	}
	else
	{
		*command_Reg_Ptr = ((uint16_t)cr) & 0x00FF;
		 function_status=(uint8_t)1;
	}

   return function_status;
}

/*********************************************************************************
*               Interrupt Register setup function
*
* Description : Interrupt number for a particular socket setup function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
				ir      - Interrupt Register Value to be setup
* Returns     : 0 - Invalid Module/ Socket number
				1 - IR  has been set
********************************************************************************/
uint8_t  Eth_Sock_setInterruptReg(uint8_t module, uint8_t sn, uint16_t ir )
{
	uint8_t function_status;
	uint16_t *interrupt_Reg_Ptr;

	interrupt_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x06) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 function_status=(uint8_t)0;
	}
	else
	{
		*interrupt_Reg_Ptr = ((uint16_t)ir) & 0x00FF;
		function_status=(uint8_t)1;
	}

   return function_status;
}

/*********************************************************************************
*               To Read the Identity Register
*
* Description : Identity register is read for a module
* Arguments   : module  - Ethernet module number (1 to  10)*
* Returns     :
********************************************************************************/

uint16_t  getIDR(uint8_t module)
{
	uint16_t IDR_Vault;
	uint16_t * IDR_Vault_Ptr;

	IDR_Vault_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0xFE) * 2);

	IDR_Vault = * IDR_Vault_Ptr;

	return IDR_Vault;
}

/*********************************************************************************
*               To Read the Command Register Value
*
* Description : Command Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual CR value if input parameters are correct
********************************************************************************/

uint8_t  Eth_Sock_getCommandReg(uint8_t module, uint8_t sn )
{
	uint8_t command_reg_value;
	uint16_t *command_Reg_Ptr;

	command_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x02) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		command_reg_value=(uint8_t)1; // This has to be verified (sujith)
	}
	else
	{
		command_reg_value = *command_Reg_Ptr;
	}

   return command_reg_value;
}


/*********************************************************************************
*               To Read the Status Register Value
*
* Description : Status Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual SR value if input parameters are correct
********************************************************************************/
uint8_t  Eth_Sock_getStatusReg(uint8_t module, uint8_t sn )
{
	uint8_t status_reg_value; //Width to be checkd for all reads
	uint16_t *status_Reg_Ptr;

	status_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x08) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		status_reg_value=(uint8_t)1; // This has to be verified (sujith )
	}
	else
	{
		status_reg_value = *status_Reg_Ptr;
	}

   return status_reg_value;
}


/*********************************************************************************
*               To Read the Interrupt Register Value
*
* Description : Interrupt Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual IR value if input parameters are correct
********************************************************************************/
uint16_t  Eth_Sock_getInterruptReg(uint8_t module, uint8_t sn )
{
	uint8_t interrupt_reg_value; //Width to be checkd for all reads
	uint16_t *interrupt_Reg_Ptr;

	interrupt_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x06) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		interrupt_reg_value=(uint8_t)0xFF; // This has to be verified (sujith )
	}
	else
	{
		interrupt_reg_value = *interrupt_Reg_Ptr;
	}

   return interrupt_reg_value;
}


/*********************************************************************************
*               To get the SourceIP  
*
* Description : SourceIP readback function
* Arguments   : module  - Ethernet module number (1 to  10)
				sipr - Pointer to the readback value of the Source IP
* Returns     : 0 - Invalid Module number
				1 - Source IP has read successfully
********************************************************************************/
uint8_t Eth_get_sourceIP(uint8_t module, uint8_t *sipr)
{
	uint16_t *SourceIP_Ptr,function_status;
	uint16_t IP1, IP2;
	SourceIP_Ptr = (uint16_t*)(WIZNET_CHIP_BASE[module-1] + SIPR*2);

	if((module < 1U) || (module > 10U))
	{
		function_status = 0U;
	}
	else
	{
		IP1 = *SourceIP_Ptr;
		sipr [0] = (uint8_t) (IP1 >>  8);
		sipr [1] = (uint8_t) (IP1 & 0x00FF);
		SourceIP_Ptr = SourceIP_Ptr + 2;
		IP2 = *SourceIP_Ptr;
		sipr [2] = (uint8_t) (IP2 >>  8);
		sipr [3] = (uint8_t) (IP2 & 0x00FF);

		function_status = 1U;
	}

	return function_status;

}


/*********************************************************************************
*               To Read the Mode Register Value
*
* Description : Mode Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual MR value if input parameters are correct
********************************************************************************/
uint16_t  Eth_Sock_getModeReg(uint8_t module, uint8_t sn )
{
	uint16_t mode_reg_value;
	uint16_t *mode_Reg_Ptr;

	mode_Reg_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x00) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		mode_reg_value=(uint8_t)1; // This has to be verified (sujith )
	}
	else
	{
		mode_reg_value = *mode_Reg_Ptr;
	}

   return mode_reg_value;
}

/*********************************************************************************
*               To close the socket
*
* Description : This function is used to close the socket
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : -1 - Invalid Module/ Socket number
				 1  - If the closing is successful
********************************************************************************/
int8_t Eth_Sock_close(uint8_t module, uint8_t sn)
{
	int8_t function_status = SOCK_OK;
	if((module < 1U) || (module > 10U) || ( sn > 7U))
	{
	  function_status=SOCKERR_SOCKNUM;
	}
	else
	{

   if( ((Eth_Sock_getModeReg(module, sn)& 0x0F) == Sn_MR_TCP) && (Eth_Sock_getTXFSR(module, sn) != Eth_Sock_getTMSReg(module, sn)) )
   {
      //uint8_t destip[4] = {0, 0, 0, 1};
      // TODO
      // You can wait for completing to sending data;
      // wait about 1 second;
      // if you have completed to send data, skip the code of erratum 1
      // ex> wait_1s();
      //     if (getSn_TX_FSR(s) == getSn_TxMAX(s)) continue;
      //
      //M20160503 : The socket() of close() calls close() itself again. It occures a infinite loop - close()->socket()->close()->socket()-> ~
      //socket(s,Sn_MR_UDP,0x3000,0);
      //sendto(s,destip,1,destip,0x3000); // send the dummy data to an unknown destination(0.0.0.1).
      Eth_Sock_setMR(module,sn,Sn_MR_UDP);
      Eth_Sock_setPort(module, sn, 0x3000);
      Eth_Sock_setCommandReg(module, sn,Sn_CR_OPEN);
      while(Eth_Sock_getCommandReg(module,sn) != 0);
      while(Eth_Sock_getStatusReg(module,sn) != SOCK_UDP);
      // To be modified sujith
     // send_data_udp(module, sn,destip,1,destip,0x3000); // send the dummy data to an unknown destination(0.0.0.1).
   }
   Eth_Sock_setCommandReg(module, sn,Sn_CR_CLOSE);
   /* wait to process the command... */
   while( Eth_Sock_getCommandReg(module, sn) );
   /* clear all interrupt of the socket. */
   Eth_Sock_setInterruptReg(module, sn, 0xFF);

   sock_io_mode[module] &= ~(1<<sn);

   sock_is_sending[module] &= ~(1<<sn);
   sock_remained_size[module][sn] = 0;
   sock_pack_info[module][sn] = 0;
   while(Eth_Sock_getStatusReg(module, sn) != SOCK_CLOSED);
	}
   return function_status;


}

int32_t send_data_udp(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len, uint8_t * addr, uint16_t port)
{
   uint8_t tmp = 0;
   uint16_t freesize = 0;
   uint32_t taddr;

   //CHECK_SOCKNUM();
   switch(Eth_Sock_getModeReg(module, sn) & 0x0F)
   {
      case Sn_MR_UDP:
      case Sn_MR_MACRAW:
      case Sn_MR_IPRAW:
         break;
//   #endif
      default:
         return SOCKERR_SOCKMODE;
   }
  // CHECK_SOCKDATA();
  taddr = ((uint32_t)addr[0]) & 0x000000FF;
  taddr = (taddr << 8) + ((uint32_t)addr[1] & 0x000000FF);
  taddr = (taddr << 8) + ((uint32_t)addr[2] & 0x000000FF);
  taddr = (taddr << 8) + ((uint32_t)addr[3] & 0x000000FF);
  if((taddr == 0) && ((Eth_Sock_getModeReg(module, sn)&Sn_MR_MACRAW) != Sn_MR_MACRAW)) return SOCKERR_IPINVALID;
  if((port  == 0) && ((Eth_Sock_getModeReg(module, sn)&Sn_MR_MACRAW) != Sn_MR_MACRAW)) return SOCKERR_PORTZERO;
  tmp = Eth_Sock_getStatusReg(module,sn);

  if((tmp != SOCK_MACRAW) && (tmp != SOCK_UDP) && (tmp != SOCK_IPRAW)) return SOCKERR_SOCKSTATUS;

  Eth_set_DestinationIP(module,sn,addr);
  Eth_set_DestinationPort(module,sn,port);
  freesize = Eth_Sock_getTMSReg(module, sn) * 1024;
  if (len > freesize) len = freesize; // check size not to exceed MAX size.
  while(1)
  {
      freesize = Eth_Sock_getTXFSR(module,sn);
      if(Eth_Sock_getStatusReg(module,sn) == SOCK_CLOSED) return SOCKERR_SOCKCLOSED;
      if( (sock_io_mode[module] & (1<<sn)) && (len > freesize) ) return SOCK_BUSY;
      if(len <= freesize) break;
   };
  Eth_Sock_sendData(module, sn, buf, len);

   #if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata) tbd sujith
        Eth_get_sourceIP(module, (uint8_t*)&taddr);
    if(taddr == 0)
       {
//         getSUBR_IGC(module,(uint8_t*)&taddr);
//         setSUBR_IGC(module,(uint8_t*)"\x00\x00\x00\x00");
     }
     else taddr = 0;
   #endif

//A20150601 : For W5300
#if _WIZCHIP_ == 5300
      Eth_Sock_setTXWRSReg(module, sn, len);
#endif
//
      Eth_Sock_setCommandReg(module,sn,Sn_CR_SEND);
	/* wait to process the command... */
	while(Eth_Sock_getCommandReg(module, sn));
   while(1)
   {
      tmp = Eth_Sock_getInterruptReg(module, sn);
      if(tmp & Sn_IR_SENDOK)
      {
    	  Eth_Sock_setInterruptReg(module,sn, Sn_IR_SENDOK);
         break;
      }
      //M:20131104
      //else if(tmp & Sn_IR_TIMEOUT) return SOCKERR_TIMEOUT;
      else if(tmp & Sn_IR_TIMEOUT)
      {
    	  Eth_Sock_setInterruptReg(module, sn, Sn_IR_TIMEOUT);
         //M20150409 : Fixed the lost of sign bits by type casting.
         //len = (uint16_t)SOCKERR_TIMEOUT;
         //break;
         #if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata)
           // if(taddr) setSUBR_IGC(module, (uint8_t*)&taddr); ( to be done sujith)
         #endif
         return SOCKERR_TIMEOUT;
      }
      ////////////
   }
   #if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata)
    //  if(taddr) setSUBR_IGC(module, (uint8_t*)&taddr); ( to be done sujith)
   #endif
   //M20150409 : Explicit Type Casting
   //return len;
   return (int32_t)len;
}




/*********************************************************************************
*               Socket Initialization function
*
*
* Description : Designates source port and protocol for the specified socket
* Arguments   : Module_No - Ethernet module number (1 to 10)
				Sock_No	 - Socket number (0 to 7)
				protocol - Designate protocol for socket
*                          SOCK_STREAM(0x01) -> TCP.
*                          SOCK_DGRAM(0x02)  -> UDP.
*               Source_Port - Designate source port for the specified socket.
							  Source port shall not be 0
  Returns     : 0 - Invalid Module number/socket number/source port
				1 - Socket has been initialized
				2 - Socket not closed
				3 - Error in sock_init
*********************************************************************************/
int8_t  Eth_Sock_Init(uint8_t module, uint8_t sn, uint8_t protocol, uint16_t port, uint8_t flag)
{
	int8_t function_status;

	if((module < 1U) || (module > 10U) || ( sn > 7U) || (port == 0U))
	{
	   function_status=(uint8_t)0;
	}
	else
	{
		switch(protocol)
		{
		      case Sn_MR_TCP :
		      {
		            uint32_t taddr;
		            Eth_get_sourceIP(module, (uint8_t*)&taddr);
		            if(taddr == 0) return SOCKERR_SOCKINIT;
			        break;
		      }
		      case Sn_MR_UDP :
		      case Sn_MR_MACRAW :
			  case Sn_MR_IPRAW :
		         break;
		      default :
		         return SOCKERR_SOCKMODE;
			}

			if((flag & 0x04) != 0) return SOCKERR_SOCKFLAG;


			if(flag != 0)
			{
		    	switch(protocol)
		   	   {
		   	   case Sn_MR_TCP:
		   		     if((flag & (SF_TCP_NODELAY|SF_IO_NONBLOCK|SF_TCP_ALIGN))==0) return SOCKERR_SOCKFLAG;
		   	         break;
		   	   case Sn_MR_UDP:
		   	        if(flag & SF_IGMP_VER2)
		   	        {
		   	          if((flag & SF_MULTI_ENABLE)==0) return SOCKERR_SOCKFLAG;
		   	        }
		   	      break;
		   	   default:
		   	      break;
		     	}
		   }
		   Eth_Sock_close(module, sn);
		   Eth_Sock_setMR(module, sn, ((uint16_t)(protocol | (flag & 0xF0))) | (((uint16_t)(flag & 0x02)) << 7));
		   Eth_Sock_setPort(module, sn,port);
		   Eth_Sock_setCommandReg(module, sn,Sn_CR_OPEN);
           /* Wait until Command is successfully accepted */
		   while(Eth_Sock_getCommandReg(module, sn));

		   sock_io_mode[module] &= ~(1 <<sn);

		   sock_io_mode[module] |= ((flag & SF_IO_NONBLOCK) << sn);
		   sock_is_sending[module] &= ~(1<<sn);
		   sock_remained_size[module][sn] = 0;
		   sock_pack_info[module][sn] = PACK_COMPLETED;
           /* Wait until Socket is open */
		   while(Eth_Sock_getStatusReg(module, sn) == SOCK_CLOSED);
		   return (int8_t)sn;
	}
	 return function_status;
}

/*********************************************************************************
*               To keep the socket in listen mode
*
* Description : This function is used to make the socket in listen mode
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : -1 - Invalid Module/ Socket number
*               -4 - if the socket failed to go in Listen mode
*               -5 - Socket mode not set as TCP
				 1 - If the function is successful
********************************************************************************/
int8_t Eth_Sock_Listen(uint8_t module, uint8_t sn)
{
	int8_t function_status=SOCK_OK;
	if((module < 1U) || (module > 10U) || ( sn > 7U))
	{
		 function_status=SOCKERR_SOCKNUM;
	}
	/* Check the mode is set to TCP or not */
	else if((Eth_Sock_getModeReg(module, sn) & 0x0F) != Sn_MR_TCP)
	{
	   function_status= SOCKERR_SOCKMODE;
	}
	else
	{
       Eth_Sock_setCommandReg(module, sn,Sn_CR_LISTEN);
       /* Wait until Command is successfully accepted */
       while(Eth_Sock_getCommandReg(module, sn));
       if (Eth_Sock_getStatusReg(module, sn) != SOCK_LISTEN)
       {
    	   Eth_Sock_close(module, sn);
           function_status =  SOCKERR_SOCKCLOSED;
       }
	}
   return function_status;
}
/*********************************************************************************
*               To Read the Transmit Memory Size Register Value
*
* Description : Transmit Memory Size Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual Transmit Memory Size value if input parameters are correct
********************************************************************************/
//Note returns in KB
uint8_t Eth_Sock_getTMSReg(uint8_t module, uint8_t sn)
{
	uint16_t tmsr_value_16bit;
	uint8_t tmsr_value;
	uint16_t *tmsr_Ptr;

	/* tmsr pointer is aligned to even address ie 20 for socket 0 and 1, 22 for socket 1 and 2) etc */
	tmsr_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x20+ (sn & 0xFE)) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
	{
		tmsr_value= 1; // This has to be verified (sujith )
    }
	else
	{
		tmsr_value_16bit = *tmsr_Ptr; // Getting 16 bit Value
		/* Check the Socket Number is even or ODD */
		if(sn & 0x01) // Odd Take the lower
		{
			tmsr_value = (uint8_t) (tmsr_value_16bit & 0x00FF);
		}
		else
		{
			/* Extract the upper byte */
			tmsr_value = (uint8_t) (tmsr_value_16bit 	>> 8);
		}

	}

	return tmsr_value;
 }
/*********************************************************************************
*               To Set the Transmit Memory Size Register Value
*
* Description : Transmit Memory Size Register for a particular socket is Set using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               tmsr    - Register value in kB
* Returns     :  NIL
********************************************************************************/
void  Eth_Sock_setTMSReg(uint8_t module, uint8_t sn,uint8_t tmsr)
{
   uint16_t *tmsr_Ptr;
   uint16_t tmsr_value_16bit;

   tmsr_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x20 + (sn & 0xFE)) * 2);
   tmsr_value_16bit = *tmsr_Ptr; // Getting 16 bit Value
   if(sn & 0x01) // Odd Take the lower
   {
   		tmsr_value_16bit = (tmsr_value_16bit & 0xFF00) | (((uint16_t)tmsr ) & 0x00FF) ;
   }
   else
   {
	   tmsr_value_16bit =  (tmsr_value_16bit & 0x00FF) | (((uint16_t)tmsr) << 8) ;
   }

   *tmsr_Ptr = tmsr_value_16bit;
}

/*********************************************************************************
*               To Set the Receive Memory Size Register Value
*
* Description : Receive Memory Size Register for a particular socket is Set using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               rmsr    - Register value in kB
* Returns     : NIL
********************************************************************************/
void  Eth_Sock_setRMSReg(uint8_t module, uint8_t sn,uint8_t rmsr)
{
   uint16_t *rmsr_Ptr;
   uint16_t rmsr_value_16bit;

   rmsr_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x28 + (sn & 0xFE)) * 2);
   rmsr_value_16bit = *rmsr_Ptr; // Getting 16 bit Value
   if(sn & 0x01) // Odd Take the lower
   {
   		rmsr_value_16bit = (rmsr_value_16bit & 0xFF00) | (((uint16_t)rmsr ) & 0x00FF) ;
   }
   else
   {
	   rmsr_value_16bit =  (rmsr_value_16bit & 0x00FF) | (((uint16_t)rmsr) << 8) ;
   }

   *rmsr_Ptr = rmsr_value_16bit;
}

/*********************************************************************************
*               Transmit Write Size Register setup function
*
* Description : Transmit Write Size for a particular socket setup function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
				twsr    - Transmit Write Size Value to be setup
* Returns     : 0 - Invalid Module/ Socket number
				1 - twsr has been set
********************************************************************************/
uint8_t  Eth_Sock_setTXWRSReg(uint8_t module, uint8_t sn, uint16_t txwrs )
{
	uint8_t function_status;
	uint16_t *txwrsr_Reg_Ptr1;
	uint16_t *txwrsr_Reg_Ptr2;

	txwrsr_Reg_Ptr1 = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x20) * 2);
	txwrsr_Reg_Ptr2 = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x22) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 function_status=(uint8_t)0;
	}
	else
	{
		*txwrsr_Reg_Ptr1 = (uint16_t)(((uint32_t)txwrs) >> 16);
		*txwrsr_Reg_Ptr2 = (uint16_t)txwrs;
		 function_status=(uint8_t)0;
	}

   return function_status;
}

/*********************************************************************************
*               To Read the Transmit Free Size Register Value
*
* Description : Transmit Free Size Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual Transmit Free Size value if input parameters are correct
********************************************************************************/
uint32_t  Eth_Sock_getTXFSR(uint8_t module, uint8_t sn)
{
	uint16_t *txfsr_Ptr1;
	uint16_t *txfsr_Ptr2;
    uint32_t free_tx_size=0;
    uint32_t free_tx_size1=1;
	txfsr_Ptr1 = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn + 0x24) * 2);
	txfsr_Ptr2 = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn + 0x26) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
    {
		 free_tx_size=(uint32_t)0;
	}
	else
	{
		 while(1)
		 {
		    free_tx_size =  (( ((uint32_t)(*txfsr_Ptr1) ) << 16) ) |  ( ((uint32_t)(*txfsr_Ptr2 & 0x0000FFFF)));
			if(free_tx_size == free_tx_size1) break;  // if first == sencond, Sn_TX_FSR value is valid.
            free_tx_size1 = free_tx_size;             // save second value into first
		 }
	}

   return free_tx_size;
}


/*********************************************************************************
*               To Write Data to TX Buffer
*
* Description : Tx Buffer of a Particular Socket is Written using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               wizdata - Pointer to Data
*               len     - Data length
* Returns     : NIL
********************************************************************************/
void Eth_Sock_sendData(uint8_t module, uint8_t sn, uint8_t *wizdata, uint32_t len)
{
   uint32_t i = 0;
   uint16_t *tx_buffer_ptr;

   if(len == 0)  return;
   tx_buffer_ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +   0x2E) * 2);
   for(i = 0; i < len ; i += 2)
   {
	   *tx_buffer_ptr =(((uint16_t)wizdata[i]) << 8) | (((uint16_t)wizdata[i+1]) & 0x00FF);
   }
}

/*********************************************************************************
*               To Send  Data to Through a particular socket
*
* Description : This function is used to Send  Data to Through a particular socket
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               buf - Pointer to Data
*               len     - Data length
* Returns     :  0  - Socket is busy
*               -1  -  if the socket or module number is incorrect
*               -5  -  if the socket mode is not set as TCP
*               -7  -  Error in SOcket status
*               -14 -  if the send data length is zero
*               -15 -  Previous send was timedout
********************************************************************************/
int32_t Eth_send(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len)
{
   uint8_t tmp=0;
   uint16_t freesize=0;
   int32_t function_status;

   if((module < 1U) || (module > 10U) || ( sn > 7U))
   	{
   		 function_status=SOCKERR_SOCKNUM;
   	}
   /* Check the mode is set to TCP or not */
   	else if((Eth_Sock_getModeReg(module, sn) & 0x0F) != Sn_MR_TCP)
   	{
   	   function_status= SOCKERR_SOCKMODE;
   	}
   	else if(len == 0)
   	{
   		function_status= SOCKERR_DATALEN;
   	}
   	else
   	{
   	   /* Get the Socket Status */
       tmp = Eth_Sock_getStatusReg(module, sn);
       if(tmp != SOCK_ESTABLISHED && tmp != SOCK_CLOSE_WAIT) return SOCKERR_SOCKSTATUS;
       if(sock_is_sending[module] & (1<<sn) )
       {
    	   /* Check for the Status of previous send command */
           tmp = Eth_Sock_getInterruptReg(module,sn);
           if(tmp & Sn_IR_SENDOK) // Previous Send was successful
           {
        	   Eth_Sock_setInterruptReg(module,sn, Sn_IR_SENDOK);
               sock_is_sending[module] &= ~(1<<sn); // reset the Sending Status Bit
           }
           else if(tmp & Sn_IR_TIMEOUT) // Previous send was timed out
           {
        	   Eth_Sock_close(module, sn); //Close the Socket
              return SOCKERR_TIMEOUT; // Return
           }
           else return SOCK_BUSY; // Return
        }
        /* Get the   TX Buffer Size */
        freesize = Eth_Sock_getTMSReg(module, sn) * 1024;
        if (len > freesize)
        {
         len = freesize; // check size not to exceed MAX size.
        }
        while(1)
        {
            /* Get the available free size */
        	freesize = Eth_Sock_getTXFSR(module, sn);
            tmp =  Eth_Sock_getStatusReg(module, sn);
            if ((tmp != SOCK_ESTABLISHED) && (tmp != SOCK_CLOSE_WAIT))
            {
            	Eth_Sock_close(module,sn);
                return SOCKERR_SOCKSTATUS;
            }
           if( (sock_io_mode[module] & (1<<sn)) && (len > freesize) ) return SOCK_BUSY;
           if(len <= freesize) break;
        }
        /* Writing Data to TX Buffer */
        Eth_Sock_sendData(module, sn, buf, len);

        Eth_Sock_setTXWRSReg(module,sn,len);


        Eth_Sock_setCommandReg(module,sn,Sn_CR_SEND);
   /* wait to process the command... */
   while(Eth_Sock_getCommandReg(module,sn));
   sock_is_sending[module] |= (1 << sn);

   function_status =  len;
   	}
   return (int32_t)function_status;
}

/*
********************************************************************************
*               To Send  Data to Through a particular socket
*               This is the Top Level Function to be used by the Application Programmer
*
* Description : This function is used to Send  Data to Through a particular socket
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               data    - Pointer to Data
*               no_of_bytes     - Data length
* Returns     : TBD (sujith)
********************************************************************************/
int32_t Eth_Send_Data (uint8_t module, uint8_t sock, uint8_t *data, uint16_t no_of_bytes)
{
	//get socket status
	int8_t socket_status=0;
	//uint8_t send_success_flag=0;
	socket_status = Eth_Sock_getStatusReg(module, sock);

	//start of send routine
	int32_t bytes_sent=0;
	if (socket_status==0x17) /* check if socket is in established state*/
	{
		bytes_sent = Eth_send(module, sock, data, no_of_bytes);
	}

//	if (bytes_sent==no_of_bytes)
//	{
//		send_success_flag = 1;
//	}
//	else
//	{
//		send_success_flag = 0;
//	}

	return bytes_sent;// send_success_flag;
	//end of send routine
}



/*********************************************************************************
*               To Read the Receive Memory Size Register Value
*
* Description : Receive Memory Size Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual Receive Memory Size value if input parameters are correct(in KB)
********************************************************************************/
uint8_t Eth_Sock_getRmsreg(uint8_t module, uint8_t sn)
{
	uint16_t rmsr_value_16bit;
	uint8_t rmsr_value;
	uint16_t *rmsr_Ptr;

	/* rmsr pointer is aligned to even adderss ie 20 for socket 0 and 1, 22 for socket 1 and 2) etc */
	rmsr_Ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + 0x28 + (sn & 0xFE)) * 2);
	if((module < 1U) || (module > 10U) || ( sn > 7U) )
	{
		rmsr_value= 1; // This has to be verified (sujith )
    }
	else
	{
		rmsr_value_16bit = *rmsr_Ptr; // Getting 16 bit Value
		/* Check the Socket Number is even or ODD */
		if(sn & 0x01) // Odd Take the lower
		{
			rmsr_value = (uint8_t) (rmsr_value_16bit & 0x00FF);
		}
		else
		{
			/* Extract the upper byte */
			rmsr_value = (uint8_t) (rmsr_value_16bit 	>> 8);
		}

	}

	return rmsr_value;
 }


/*********************************************************************************
*               To Read the Receive Memory Size Register Value
*
* Description : Receive Memory Size Register for a particular socket is read using this function
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     : 1 - Invalid Module/ Socket number
				Actual Receive Memory Size value if input parameters are correct(in KB)
********************************************************************************/
uint32_t Eth_get_RX_RSR(uint8_t module,uint8_t sn)
{
   uint32_t received_rx_size=0;
   uint32_t received_rx_size_u=0;
   uint32_t received_rx_size_l=0;
   uint32_t received_rx_size1=1;
   uint16_t *received_rx_size_ptr;

   while(1)
   {
	  received_rx_size_ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +   0x28) * 2);
	  received_rx_size_u = *received_rx_size_ptr;
	  received_rx_size_ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +   0x2A) * 2);
	  received_rx_size_l = *received_rx_size_ptr;
	  received_rx_size = (received_rx_size_u << 16 )| (received_rx_size_l & 0x0000FFFF);
	  if(received_rx_size == received_rx_size1) break;
      received_rx_size1 = received_rx_size;                                      // if first == sencond, Sn_RX_RSR value is valid.
   }                                                                             // save second value into first
   return received_rx_size + (uint32_t)((sock_pack_info[module][sn] & 0x02) ? 1 : 0);
}


/*********************************************************************************
*               To Read the Wiznet Receive memory
*
* Description :  This function is used to read the Wiznet RX Buffer
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               wizdata - Pointer to Receive Data
*               len     - Length of data to be received
* Returns     :  NIL
********************************************************************************/

void wiznet_recv_data(uint8_t module, uint8_t sn, uint8_t *wizdata, uint32_t len)
{
	uint16_t rd = 0;
	uint32_t i = 0;
	uint16_t *rd_ptr;

	rd_ptr = (uint16_t*) ( WIZNET_CHIP_BASE[module-1] + (_W5300_IO_BASE_ + _WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*sn +  0x30) * 2);

	if(len == 0) return;

	for(i = 0; i < len; i++)
	{
	   if((i & 0x01)==0)
	   {
	     // rd = getSn_RX_FIFOR_IGC(module, sn);
	      rd = *rd_ptr;
	      wizdata[i]   = (uint8_t)(rd >> 8);
	   }
	   else
	   {
		  wizdata[i] = (uint8_t)rd;  // For checking the memory access violation
	   }
	}
	sock_remained_byte[module][sn] = (uint8_t)rd; // back up the remaind fifo byt
}

/*********************************************************************************
*               To Receive the Data from specified Ethernet Module
*
* Description :  This function is used to receive the Data from specified Ethernet Module
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               buf - Pointer to Receive Data
*               len     - Length of data to be received
* Returns     : -1  - Invalid Module or socket number
*               -5  - Socket mode not set as TCP
*               -7  - Error in Socket Status
*               -14 - Data length is zero
*               -20 - Timeout
*               Actual Length of Data in case of Success
*
********************************************************************************/

int32_t Eth_Receive(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len)
{
   uint8_t  tmp = 0;
   uint16_t recvsize = 0;
   uint8_t head[2];
   uint16_t mr;
   int32_t function_status= SOCK_OK;


   if((module < 1U) || (module > 10U) || ( sn > 7U))
   	{
   		 function_status=SOCKERR_SOCKNUM;
   	}
   	else if(len == 0)
   	{
   		function_status = SOCKERR_DATALEN;
   	}
   	else
   	{
       recvsize = Eth_Sock_getRmsreg(module,sn) * 1024; // To make it Bytes

       if(recvsize < len) len = recvsize;
       if(sock_remained_size[module][sn] == 0)
       {
	       uint32_t timeout_cnt=0;
           while(1)
          {
        	   timeout_cnt++;
    	       recvsize =  Eth_get_RX_RSR(module,sn);
               tmp = Eth_Sock_getStatusReg(module,sn);
               if (tmp != SOCK_ESTABLISHED)
               {
                   if(tmp == SOCK_CLOSE_WAIT)
                   {
                        if(recvsize != 0) break;
                        else if(Eth_Sock_getTXFSR(module, sn) == (Eth_Sock_getTMSReg(module,sn) *1024))
                        {
            	             Eth_Sock_close(module,sn);
                             return SOCKERR_SOCKSTATUS;
                        }
               }
               else
               {
                	Eth_Sock_close(module, sn);
                    return SOCKERR_SOCKSTATUS;
               }
              }
              if((sock_io_mode[module] & (1<<sn)) && (recvsize == 0)) return SOCK_BUSY;
              if(recvsize != 0) break;

              if (timeout_cnt>350) /*Updated on 17.06.22 based on old library testing*/
              {
        	     return -20;
              }
         }
      }


      if((sock_remained_size[module][sn] == 0) || (Eth_Sock_getModeReg(module, sn) & Sn_MR_ALIGN))
      {
         mr = (*((uint16_t*) WIZNET_CHIP_BASE[module-1]));
         if((Eth_Sock_getModeReg(module, sn) & Sn_MR_ALIGN)==0)
         {
    	    wiznet_recv_data(module, sn,head,2);
            if(mr & MR_FS)
              recvsize = (((uint16_t)head[1]) << 8) | ((uint16_t)head[0]);
            else
               recvsize = (((uint16_t)head[0]) << 8) | ((uint16_t)head[1]);
              sock_pack_info[module][sn] = PACK_FIRST;
          }
          sock_remained_size[module][sn] = recvsize;
      }
      if(len > sock_remained_size[module][sn]) len = sock_remained_size[module][sn];
       recvsize = len;
      if(sock_pack_info[module][sn] & PACK_FIFOBYTE)
      {
        *buf = sock_remained_byte[module][sn];
         buf++;
         sock_pack_info[module][sn] &= ~(PACK_FIFOBYTE);
         recvsize -= 1;
         sock_remained_size[module][sn] -= 1;
      }
      if(recvsize != 0)
      {
	   wiznet_recv_data(module,sn, buf, recvsize);
	   Eth_Sock_setCommandReg(module, sn,Sn_CR_RECV);
       while(Eth_Sock_getCommandReg(module, sn));
      }
      sock_remained_size[module][sn] -= recvsize;
   if(sock_remained_size[module][sn] != 0)
   {
      sock_pack_info[module][sn] |= PACK_REMAINED;
      if(recvsize & 0x1) sock_pack_info[module][sn] |= PACK_FIFOBYTE;
   }
   else sock_pack_info[module][sn] = PACK_COMPLETED;
   if(Eth_Sock_getModeReg(module,sn) & Sn_MR_ALIGN) sock_remained_size[module][sn] = 0;
  function_status = len;
   	}
   return (int32_t)function_status;
}

/*********************************************************************************
*               To Receive the Data from specified Ethernet Module
*
* Description :  This is the TOP Level API to receive the Data from specified Ethernet Module
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               buf     - Pointer to Receive Data
*               tcp_server_addr -  Remote server Address
*               tcp_server_port - Remote Server Port
*               no_of_bytes_to_be_received     - Length of data to be received
* Returns     :
*               Actual Length of Data in case of Success
*               Negative Number in case of Failure
*
********************************************************************************/

int32_t Eth_Receive_Data (uint8_t module, uint8_t sock,  uint8_t *buf, uint16_t no_of_bytes_to_be_received)
{
	int8_t socket_status=0;
	int32_t no_of_bytes_rcvd=0;
	int32_t no_of_bytes_rcvd_2nd=0;

	socket_status = Eth_Sock_getStatusReg(module, sock);

	if (socket_status==0x17) /* if TCP socket is established*/
	{
	    no_of_bytes_rcvd = Eth_Receive(module, sock, buf, no_of_bytes_to_be_received);
	    // This loop is executed if more than MTU is received
	    while ( (no_of_bytes_rcvd < no_of_bytes_to_be_received) && (no_of_bytes_rcvd > 0))// this will happen when data received is more than MTU size
	    {
		  no_of_bytes_rcvd_2nd = Eth_Receive(module, sock, (buf+no_of_bytes_rcvd), (no_of_bytes_to_be_received-no_of_bytes_rcvd));
		  no_of_bytes_rcvd = no_of_bytes_rcvd + no_of_bytes_rcvd_2nd;
	    }

	}

	return no_of_bytes_rcvd;

}

/*********************************************************************************
*               To Connect to TCP server from a socket
*
* Description :  This function is used to Connect to TCP server from a socket
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
*               addr -  Remote server Address
*               port - Remote Server Port
* Returns     :  -4  - Socket closed
*                -13 - Socket error timed out
*                -12 - Invalid target IP
*                -11 - Invalid Target port
*                -9  - Timeout
********************************************************************************/


int8_t Eth_sock_connect(uint8_t module, uint8_t sn, uint8_t * addr, uint16_t port)
{

	uint32_t taddr;
		int8_t function_status =  SOCK_OK;


		taddr = ((uint32_t)addr[0] & 0x000000FF);
		taddr = (taddr << 8) + ((uint32_t)addr[1] & 0x000000FF);
		taddr = (taddr << 8) + ((uint32_t)addr[2] & 0x000000FF);
		taddr = (taddr << 8) + ((uint32_t)addr[3] & 0x000000FF);
		if((module < 1U) || (module > 10U) || ( sn > 7U))
		{
		   function_status=SOCKERR_SOCKNUM;
		}
		else if( taddr == 0xFFFFFFFF || taddr == 0)
	    {
			function_status= SOCKERR_IPINVALID;
	    }
		else if(port == 0)
		{
			function_status= SOCKERR_PORTZERO;
		}
		else
		{
		   Eth_set_DestinationIP(module, sn,addr);
		   Eth_set_DestinationPort(module,sn,port);
		   Eth_Sock_setCommandReg(module, sn,Sn_CR_CONNECT);
		   while(Eth_Sock_getCommandReg(module, sn));
		   if(sock_io_mode[module] & (1<<sn)) return SOCK_BUSY;

		   uint8_t timeout_cnt=0;
		   while(Eth_Sock_getStatusReg(module, sn) != SOCK_ESTABLISHED)
	       {
			   timeout_cnt++;
			   if (Eth_Sock_getInterruptReg(module, sn) & Sn_IR_TIMEOUT)
			   {
				   Eth_Sock_setInterruptReg(module, sn, Sn_IR_TIMEOUT);
				   function_status=  SOCKERR_TIMEOUT;
				   break;
			   }

			   if (Eth_Sock_getStatusReg(module, sn) == SOCK_CLOSED)
			   {
				   function_status= SOCKERR_SOCKCLOSED;
				   break;
			   }

			   if (timeout_cnt>3)
			   {
				   function_status= -9;
				   break;
			   }
		  }

		}

	   return function_status;
}



/*********************************************************************************
*               To disconnect the socket
*
* Description :  This function is used to Connect to TCP server from a socket
* Arguments   : module  - Ethernet module number (1 to  10)
*               sn      - Socket number( 0 to 7)
* Returns     :  -4  - Socket closed
*                -13 - Socket error timed out
*                -12 - Invalid target IP
*                -11 - Invalid Target port
*                -9  - Timeout
********************************************************************************/
int8_t Eth_sock_disconnect(uint8_t module, uint8_t sn)
{

	int8_t function_status =  SOCK_OK;

		if((module < 1U) || (module > 10U) || ( sn > 7U))
		{
		   function_status=SOCKERR_SOCKNUM;
		}
		/* Check the mode is set to TCP or not */
	    else if((Eth_Sock_getModeReg(module, sn) & 0x0F) != Sn_MR_TCP)
	    {
	        function_status= SOCKERR_SOCKMODE;
	    } 
		else
		{  
		   Eth_Sock_setCommandReg(module, sn,Sn_CR_DISCON);
		   /* wait to process the command... */
		   while(Eth_Sock_getCommandReg(module, sn));
		   sock_is_sending[module] &= ~(1<<sn);
		   if(sock_io_mode[module] & (1<<sn)) return SOCK_BUSY;

		   while(Eth_Sock_getStatusReg(module, sn) != SOCK_CLOSED)
	       {
			   if (Eth_Sock_getInterruptReg(module, sn) & Sn_IR_TIMEOUT)
			   {
				   Eth_Sock_close(module,sn);
				   function_status=  SOCKERR_TIMEOUT;
				   break;
			   }
		  }

		}

	   return function_status;
}

