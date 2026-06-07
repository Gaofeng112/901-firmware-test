/*
 *  Author: piaoqy@BMTI
 *  Date: 2023.07.11
 */

OUTPUT_ARCH(sparc)
__DYNAMIC  =  0;

/*
 * The memory map looks like this:
 * +--------------------+ <- low memory
 * | .text              |
 * |        etext       |
 * |        ctor list   | the ctor and dtor lists are for
 * |        dtor list   | C++ support
 * |        _endtext    |
 * +--------------------+
 * | .data              | initialized data goes here
 * |        _sdata      |
 * |        _edata      |
 * +--------------------+
 * | .bss               |
 * |        __bss_start | start of bss, cleared by crt0
 * |        _end        | start of heap, used by sbrk()
 * +--------------------+
 * |    heap space      |
 * |        _ENDHEAP    |
 * |    stack space     |
 * |        __stack     | top of stack
 * +--------------------+ <- high memory
 */

/* TODO */
/*
    For thread situation, core0 is the master program, core1-7 are the slave programs.
    All programs share the same text, data, bss, heap segments, except stack.
*/
START_ADDR_COREN = 0x04000000;
STACK_BOTTOM_CORE0 = 0x0ffffe00;
STACK_BOTTOM_CORE1 = 0x0efffe00;
STACK_BOTTOM_CORE2 = 0x0dfffe00;
STACK_BOTTOM_CORE3 = 0x0cfffe00;
STACK_BOTTOM_CORE4 = 0x0bfffe00;
STACK_BOTTOM_CORE5 = 0x0afffe00;
STACK_BOTTOM_CORE6 = 0x09fffe00;
STACK_BOTTOM_CORE7 = 0x08fffe00;

MEM_ORIGIN = START_ADDR_COREN;
STACK_BOTTOM = STACK_BOTTOM_CORE0;
RAM_LENGTH = STACK_BOTTOM - MEM_ORIGIN;
MEMORY
{
    ram (wx) : ORIGIN = MEM_ORIGIN, LENGTH = RAM_LENGTH
}

ENTRY (_start);
SECTIONS
{
    .text :
    {
        _stext = .;
        stext = .;
        *trap.o(.text);     /* Must be the first place. Start from the start of file */
        *(.text)
        . = ALIGN(0x10);
        
        *(.eh_frame)
        . = ALIGN(0x10);
        
        /* *(.gnu.linkonce.t*) */
        /* C++ constructors */
        __CTOR_LIST__ = .;
        LONG((__CTOR_END__ - __CTOR_LIST__) / 4 - 2)
        *(.ctors)
        LONG(0)
        __CTOR_END__ = .;
        __DTOR_LIST__ = .;
        LONG((__DTOR_END__ - __DTOR_LIST__) / 4 - 2)
        *(.dtors)
        LONG(0)
        __DTOR_END__ = .;
        
        *(.rodata*)
        /* *(.gnu.linkonce.r*) */
        . = ALIGN(0x10);

        *(.init)
        *(.fini)
        *(.lit)
        *(.shdata)
        . = ALIGN(0x10);
        etext = .;
        _etext = .;
    } > ram
  
    /*
    .dynamic	  : { *(.dynamic) 	} >ram
    .got		  : { *(.got) 		} >ram
    .plt   	  : { *(.plt) 		} >ram
    .hash		  : { *(.hash)		} >ram
    .dynrel	  : { *(.dynrel)	} >ram
    .dynsym	  : { *(.dynsym)	} >ram
    .dynstr	  : { *(.dynstr)	} >ram
    .hash		  : { *(.hash)		} >ram
    */
  
    .data :
    {
        . = ALIGN(0x10);
        _sdata = .;
        sdata = .;
        *(.data)
        /*
        *(.gnu.linkonce.d*)
        *(.gcc_except_table)
        */
        . = ALIGN(0x10);
        edata = .;
        _edata = .;
    } > ram

    .shbss :
    {
        *(.shbss)
    }

    .bss :
    {
        . = ALIGN(0x10);
        _bss_start = .;
        bss_start = .;
        *(.bss)
        *(COMMON)
        . = ALIGN(0x10);
        end = .;
        _end = .;
    }  > ram
    
    .jcr . (NOLOAD)  :
    {
        *(.jcr) 
    }

    .stab . (NOLOAD) :
    {
        [ .stab ]
    }

    .stabstr . (NOLOAD) :
    {
        [ .stabstr ]
    }
}
