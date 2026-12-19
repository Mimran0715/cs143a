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
//and same for mapping the page tables
//ptd is an array of points int **
//pt1 and pt1 are arrays of ints int * p = int p[i]
//uint32_t page_directory[1024] __attribute__((aligned(4096)));
int * page_directory = (int*)0x171000;
int * page_table = (int*)0x172000;
int * page_table2 = (int*)0x173000;
//uint32_t page_table[1024] __attribute__((aligned(4096)));
//uint32_t page_table2[1024] __attribute__((aligned(4096)));
//uint32_t memory[0x7fffff] __attribute__((aligned(4096)));
/*
void * get_physaddr(void * virtualaddr){
	uint32_t pdindex = (uint32_t)virtualaddr >> 22; 
	uint32_t ptindex = (uint32_t)virtualaddr >> 12 & 0x03FF;
	uint32_t offset = (uint32_t)virtualaddr&0xfff;
	uint32_t *pd, *pt, ptable;

	if ((page_directory[pdindex] & 0x3) == 0x3) { // be sure both read/write and present flags are set 
		pd = (uint32_t *)(page_directory[pdindex] & 0xFFFFF000);
		//this is the address where the page table that we need is located, so treat pd as an array into the page table 

		if ((pd[ptindex] & 0x3) == 0x3) { // this is prob checking r/w and present flags
			ptable = pd[ptindex] & 0xFFFFF000;// these are the high order bits of physaddr

			pt = (uint32_t *)ptable;

			return (void *)(pt + offset);
		} else
			return 0x0;
	} else
		return 0x0;
}

uint32_t get_phys(void *virtualaddr){
	uint32_t page_num = (uint32_t) virtualaddr>>22;
	//uint32_t mask = 255;
	uint32_t offset = (uint32_t)virtualaddr&0xff; // 0xff = 255
	uint32_t phys = page_num + offset;
	return phys;
}*/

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
	int p2offset = (int) 1024*PAGESIZE;
	printk("Hello from C\n");
	for (i = 0; i < 1024 ; i++) {
		int p = (int)(i * PAGESIZE); //32 before int* before 
		//sum += *p; 
		//someone said offset is 3 not 2
		page_table[i] = p | 3; 
		page_table2[i] = p2offset+(p | 3);// (0x1000*i + offset)|3  
		page_directory[i] = 3;

	}
	printk("Hello from C\n");
	//printk(
	page_directory[0] = 0x172000 | 0x3; // set r/w + present flags
	page_directory[1] = 0x173000 | 0x3; 

	printk("Hello from C\n");
	lcr3((unsigned int)page_directory);//lcd((int)ptd)
	printk("Hello from C -- we are done with the program we have loaded the page \n");
	halt(); 
	return sum; 
}


