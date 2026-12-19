#include "console.h"
#include <stdlib.h>
#include <stdint.h>
extern int pt_table;
extern int ptd_table;
#define NUMPAGES 32 // num pages per table
#define PAGESIZE 4096 // num of bytes in page table, page, and page table dir
#define base 0x80000000

// 2 page tables are needed
// a page table is 4kb in size, each contains 1024 page table entries (4bytes), each PTE points to 4kb in physical memory, 
// Declare regions of memory to hold the Page Table Directory and Page
// Tables
// Load the Page Table Entries in Page Table(s) with the correct physical
// addresses and flags. 
// Make the Page Table Directory entries point to the start of each page table
// Load CR3 with the start address of Page Table Directory
// A page table is an array of 1024 * 32-bit entries (conveniently fitting into a single 4KB page).
// A page directory also consists of 1024 * 32-bit entries (again fitting into a single page), each pointing to a page table.
static inline void lcr3(unsigned int val)
{   
	asm volatile("movl %0,%%cr3" : : "r" (val));
}

static inline void halt(void)
{
	asm volatile("hlt" : : );
}
//you would need to write the addresses of pt1 and pt2 into the location in memory that ptd is pointing to
int * page_directory = (int*)0x171000;
int main(void)
{
	int i; 
	int sum = 0;
	/*int *dir = &ptd_table;
	  int *oldpage_table = &pt_table;
	  int dirindex = 0;*/
	// Initialize the console
	uartinit(); 

	printk("Hello from C\n");

	// Create your page table here
	int j;
	int address = 0x172000;
	//sum += *p; 
	//someone said offset is 3 not 2
	for(j = 0; j < 64; j++){
		address = address + 0x1000;
		int * page_table = (int*)address;
		int offset = (int) 1024*PAGESIZE*j;
		for(i = 0; i < 1024 ; i++) {
			int p = (int)(i * PAGESIZE); //32 before int* before 
			page_table[i] = offset+(p | 3);// (0x1000*i + offset)|3  
		}
		page_directory[j] = address | 0x3;
	}
	printk("Hello from C\n");
	lcr3((unsigned int)page_directory);//lcd((int)ptd)
	printk("Hello from C -- we are done with the program we have loaded the page \n");
	halt(); 
	return sum; 
}


