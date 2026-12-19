#include<stdio.h>
#include<stdint.h>

void * get_physaddr(void * virtualaddr)
{
	/*
	   printf("val of vaddr %x\n", virtualaddr);
	//printf("val of vaddr long %lu\n", (unsigned long)virtualaddr);
	unsigned long pdindex = (unsigned long)virtualaddr >> 22;
	printf("val of pdindex %lu\n", pdindex);
	unsigned long ptindex = (unsigned long)virtualaddr >> 12 & 0x03FF;
	printf("val of ptindex %lu\n", ptindex);
	unsigned long * pd = (unsigned long *)0xFFFFF000;
	printf("val of pd %x\n", pd);
	unsigned long * pt = ((unsigned long *)0xFFC00000) + (0x400 * pdindex);
	printf("val of pt %x\n", pt);
	return (void *)(pt[ptindex]); //& ~0xFFF) + ((unsigned long)virtualaddr & 0xFFF));
	//return (void *)((pt[ptindex] & ~0xFFF) + ((unsigned long)virtualaddr & 0xFFF));
	//void * x = (void *) pdindex;
	//return x;
	 */
	uint32_t pdindex = (uint32_t)virtualaddr >> 22;
	uint32_t ptindex = (uint32_t)virtualaddr >> 12 & 0x03FF;

	uint32_t *pd, *pt, ptable;

	if ((page_directory[pdindex] & 0x3) == 0x3) {
		pd = (uint32_t *)(page_directory[pdindex] & 0xFFFFF000);

		if ((pd[ptindex] & 0x3) == 0x3) {
			ptable = pd[ptindex] & 0xFFFFF000;

			pt = (uint32_t *)ptable;

			return (physaddr_t *)(pt + ((uint32_t)(virtualaddr)&0xFFF));
		} else
			return 0x0;
	} else
		return 0x0;
}

int main(int argc, char *argv[])
{
	int a = 3;
	unsigned long pa_long = (unsigned long ) get_physaddr(&a);
	unsigned int pa = (unsigned int ) pa_long;
	printf("val of pa %lu\n", pa_long);
	printf("val of pa %u\n", pa);
	return 0;
}
