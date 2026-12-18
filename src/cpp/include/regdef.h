/* regdef.h - Port address definitions for PCIeLP- and MiniPCIe-SYNCCLOCK products
 *
 * 20170818 rjm formatting
 * 20150620 jck Master_Intr_Enable_Port added for driver support
 * 20141208 jck port to gen 2 products. All regs on mult of 0x08 spacing
 * 20030905 JCK FIX COMMENT ON Ext_Polarity: 0=^, 1=V
 * 19980626 JCK RAMFIFO port moved from x16 to x18
 */

/* 
 * All addresses are relative to the configured BASE address.
 * RO means Read Only. RW means Read/Write. WO means Write Only.
 */

#define Sec10_Usec1_Port         0x00 // LONG RO latch new time & read ms8..us1 bits
#define Year1_Min1_Port          0x08 // LONG RO read latched hr8..min1 bits
/* READING ANY OF THE FOLLOWING PORTS WILL CLEAR EXT READY FLAG */
#define Ext_Sec10_Usec1_Port     0x10 // LONG RO ext. time tag msec..usec    
#define Ext_Year1_Min1_Port      0x18 // LONG RO ext. time tag 10sec ..10msec
#define Ext_100ns_Port           0x20 // BYTE RO ext. time tag 100ns .. 0000 

#define Status_Port              0x30 // status & interrupt enables 
#define Ext_Ready                0x01 // RO Ext. Time Tag Data Ready if 1
#define Trigger_Sim_Ext_Time_Tag 0x01 // WO bit0 = 1: Fake ext. time tag 
#define Response_Ready           0x02 // RO Command Response Ready if 1
#define RAM_FIFO_Ready           0x04 // RO RAM FIFO data ready 
#define Match                    0x08 // RO Match register toggles on Match 
#define Reset_Match              0x08 // WO bit3= 1: Reset Match reg 
#define Heartbeat                0x10 // RO Heartbeat pulse detected if 1 
#define Reset_Heartbeat          0x10 // WO bit4 = 1: Reset Heartbeat flag
#define Ext_Polarity             0x20 // RW External event input polarity 0=^ 1=V
#define Sync_OK                  0x40 // RO In-sync to time reference if 1 

#define Control_Port             0x38
#define Ext_Intr_Enb             0x01 // RW Ext. Time Tag Intr Enable   
#define Command_Rdy_Intr_Enb     0x02 // RW Command Response Ready Intr Enable 
/* The RAM_FIFO_Rdy_Intr_Enb bit is implemented for -RAMFIFO option ONLY  */ 
#define RAM_FIFO_Rdy_Intr_Enb    0x04 // RW RAM FIFO Ready Intr Enable
#define Time_Match_Intr_Enb      0x08 // RW Time Match Intr Enable   
#define Heartbeat_Intr_Enb       0x10 // RW Heartbeat  Intr Enable   
#define Matchext_Enb             0x20 // RW Enables Match Extension past 10**3 usec

#define Mult_Frac_Port           0x40 // implemented for -MULFRAC option only 
#define MulFrac2                 0x01 // WO select X2 or /2  
#define MulFrac4                 0x02 // WO select X4 or /4  
#define Frac                     0x80 // WO select fraction speed 
#define Mult                     0x00 // WO select multiple speed 

#define Match_Usec10_Usec1_Port  0x48 // WO 10**1,10**0 match usec 
#define Match_Msec1_Usec100_Port 0x50 // WO 10**3,10**2 match usec 

#define RAM_FIFO_Port            0x58 // RO RAM FIFO 

#define Dual_Port_Address_Port   0x60 // WO Dual Port RAM Address 

#define Dual_Port_Data_Port      0x68 // RW Dual Port RAM Data 

/* Master_Intr_Enable_Port is typically only used by driver. */
/* Users debugging interrupt applications may read Local_IRQ. */
#define Master_Intr_Enable_Port  0xff8
#define Master_Intr_Enable       0x01  // RW set to allow local IRQ to assert Bus IRQ
#define MIE_AND_Local_IRQ        0x02  // RO Allows driver to check if Bus IRQ is asserted by SYNCCLOCK
#define Local_IRQ                0x04  // RO Useful for debugging

/* Because different option sets for SYNCCLOCK will have different interrupt sources (and
 * associated enables), a master interuppt enable allows one driver to support all option sets.
 *
 * Driver will typically use Master_Intr_Enable to enable/disable IRQ assertion across the bus 
 * interface. User application s/w will typically control individual interrupt enables (for match 
 * or heartbeat etc) to generate a internal IRQ (Local_IRQ)which is ANDed with Master_Intr_Enable 
 * to assert bus IRQ.
 *
 * For example , the basic SYNCCLOCK has match and heartbeat and external event registers:
 * So Local_IRQ =  (Match     .AND. Time_Match_Intr_Enb)
 *            .OR. (Heartbeat .AND. Heartbeat_Intr_Enb)
 *            .OR. (Ext_Ready .AND. Ext_Intr_Enb)
 * Bus IRQ = Local_IRQ .AND. Master_Intr_Enable 
 */