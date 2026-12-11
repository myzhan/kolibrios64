/*=====================================================================
  z80.c -> Main File related to the Z80 emulation code.

  Please read documentation files to know how this works :)

  Thanks go to Marat Fayzullin (read z80.h for more info), Raúl Gomez
  (check his great R80 Spectrum emulator!), Philip Kendall (some code
  of this emulator, such as the flags lookup tabled are from his fuse
  Spectrum emulator) and more people I forget to name here ...

 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation; either version 2 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

 Copyright (c) 2000 Santiago Romero Iglesias.
 Email: sromero@escomposlinux.org
 ======================================================================*/

#include "z80.h"
#include "tables.h"


#include "macros.c"


/*====================================================================
  void Z80Reset( Z80Regs *regs, int cycles )

  This function simulates a z80 reset by setting the registers
  to the values they are supposed to take on a real z80 reset.
  You must pass it the Z80 register structure and the number
  of cycles required to check for interrupts and do special
  hardware checking/updating.
 ===================================================================*/
void Z80Reset( Z80Regs *regs, int int_cycles )
{
   /* reset PC and the rest of main registers: */
   regs->PC.W = regs->R.W = 0x0000;

   regs->AF.W = regs->BC.W = regs->DE.W = regs->HL.W =
   regs->AFs.W = regs->BCs.W = regs->DEs.W = regs->HLs.W =
   regs->IX.W = regs->IY.W = 0x0000;

   /* Make the stack point to $F000 */
   regs->SP.W = 0xF000;

   /* reset variables to their default values */
   regs->I = 0x00;
   regs->IFF1 = regs->IFF2 = regs->IM = regs->halted = regs->ei_delay = 0;
   regs->ICount = regs->frame_cycles = int_cycles;

   regs->IRequest = INT_NOINT;
   regs->we_are_on_ddfd = regs->dobreak = regs->BorderColor = 0;

//#ifdef _DEBUG_
   regs->DecodingErrors = 1;
//#endif

}


/* Run until the next ULA frame boundary, carrying any cycle overshoot. */
void Z80Frame(Z80Regs *regs)
{
   byte opcode;
   eword tmpreg, ops, mread, tmpreg2;
   unsigned int tempdword;
   unsigned short tempword;

   while (regs->ICount > 0)
   {
     int cycles_before = regs->ICount;
     if (regs->halted) {
        AddCycles(4);
        AddR(1);
     } else {
       /* read the opcode from memory (pointed by PC) */
       opcode = Z80ReadMem(regs->PC.W);
       regs->PC.W++;

       /* increment the R register and decode the instruction */
       AddR(1);
       switch(opcode)
       {
             #include "opcodes.c"
          case PREFIX_CB:
             AddR(1);
             #include "op_cb.c"
             break;
          case PREFIX_ED:
             AddR(1);
             #include "op_ed.c"
             break;
          case PREFIX_DD:
          case PREFIX_FD:
             AddR(1);
             if( opcode == PREFIX_DD )
             {
               #define REGISTER regs->IX
               regs->we_are_on_ddfd = WE_ARE_ON_DD;
               #include "op_dd_fd.c"
               #undef  REGISTER
             }
             else
             {
               #define REGISTER regs->IY
               regs->we_are_on_ddfd = WE_ARE_ON_FD;
               #include "op_dd_fd.c"
               #undef  REGISTER
             }
             regs->we_are_on_ddfd = 0;
             break;
       }

     }
     if (regs->ICount >= cycles_before) AddCycles(4);
     if (regs->ei_delay) regs->ei_delay--;
   }
   regs->ICount += regs->frame_cycles;
   if (regs->IFF1 && !regs->ei_delay)
      Z80Interrupt(regs, INT_IRQ);
}

void Z80Interrupt(Z80Regs *regs, word ivec)
{
   word intaddress;
   (void)ivec;
   regs->halted = 0;
   PUSH(PC);
   regs->IFF1 = regs->IFF2 = 0;
   AddR(1);
   switch (regs->IM) {
     case 0: r_PC = 0x0038; AddCycles(12); break;
     case 1: r_PC = 0x0038; AddCycles(13); break;
     case 2:
       intaddress = (regs->I << 8) | 0xff;
       regs->PC.B.l = Z80ReadMem(intaddress);
       regs->PC.B.h = Z80ReadMem(intaddress + 1);
       AddCycles(19);
       break;
   }
}

/*====================================================================
  byte Z80MemRead( register word address )

  This function reads from the given memory address. It is not inlined,
  and it's written for debugging purposes.
 ===================================================================*/
byte Z80MemRead( register word address, Z80Regs *regs )
{
  return(Z80ReadMem(address));
}


/*====================================================================
  void Z80MemWrite( register word address, register byte value )

  This function writes on memory the given value. It is not inlined,
  ands it's written for debugging purposes.
 ===================================================================*/
void Z80MemWrite( register word address, register byte value, Z80Regs *regs )
{
  Z80WriteMem( address, value, regs );
}


/* Read the active-low keyboard matrix on even ULA ports. */
byte Z80InPort(word port)
{
   if (port & 1) return 0xff;
   unsigned rows = port >> 8;
   byte value = 0xbf;
   for (unsigned row = 0; row < 8; ++row)
      if (!(rows & (1u << row))) value &= keyboard_rows[row];
   return value;
}

/*====================================================================
  void Z80OutPort( register word port, register byte value )

  This function outs a value to a given I/O port. It is not inlined,
  and it's written for debugging purposes.
 ===================================================================*/
void Z80OutPort( register Z80Regs *regs,
                 register word port, register byte value )
{
    /* change border colour */
    if( ! (port & 0x01) )
        regs->BorderColor = (value & 0x07);
}



/*====================================================================
   static void Z80FlagTables ( void );

   Creates a look-up table for future flag setting...
   Taken from fuse's sources. Thanks to Philip Kendall.
 ===================================================================*/
void Z80FlagTables(void)
{
  int i,j,k;
  byte parity;

  for(i=0;i<0x100;i++) {
    sz53_table[i]= i & ( FLAG_3 | FLAG_5 | FLAG_S );
    j=i; parity=0;
    for(k=0;k<8;k++) { parity ^= j & 1; j >>=1; }
    parity_table[i]= ( parity ? 0 : FLAG_P );
    sz53p_table[i] = sz53_table[i] | parity_table[i];
  }

  sz53_table[0]  |= FLAG_Z;
  sz53p_table[0] |= FLAG_Z;
}

