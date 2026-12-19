#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <assert.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include <sys/mman.h>


#include <sys/types.h>
#include <unistd.h>

// Format of an ELF executable file

#define ELF_MAGIC 0x464C457FU  // "\x7FELF" in little endian

// File header
struct elfhdr {
	unsigned int magic;  // must equal ELF_MAGIC
	unsigned char elf[12];
	unsigned short type;
	unsigned short machine;
	unsigned int version;
	unsigned int entry;
	unsigned int phoff;
	unsigned int shoff;
	unsigned int flags;
	unsigned short ehsize;
	unsigned short phentsize;
	unsigned short phnum;
	unsigned short shentsize;
	unsigned short shnum;
	unsigned short shstrndx;
};

// Program section header
struct proghdr {
	unsigned int type;
	unsigned int off;
	unsigned int vaddr;
	unsigned int paddr;
	unsigned int filesz;
	unsigned int memsz;
	unsigned int flags;
	unsigned int align;
};

// Values for Proghdr type
#define ELF_PROG_LOAD           1

// Flag bits for Proghdr flags
#define ELF_PROG_FLAG_EXEC      1
#define ELF_PROG_FLAG_WRITE     2
#define ELF_PROG_FLAG_READ      4


int main(int argc, char* argv[]) {
	struct elfhdr elf;
	struct proghdr ph;
	int (*sum)(int a, int b);
	void *entry = NULL;
	int ret; 

	FILE* file = fopen(argv[1], "rb");
	if(file) {
		fread(&elf, 1, sizeof(elf), file);
		//printf("elf header %d\n", elf.magic);
		//printf("elf header %d\n", elf.phoff);
		fseek (file, elf.phoff, SEEK_SET);

		//printf("elf size of p header%d\n", elf.phentsize);
		//printf("elf no of p headers  %d\n", elf.phnum);
		int i;
		void * code_va;
		for(i = 0; i < elf.phnum; i++){

			fread(&ph, 1, sizeof(ph), file);
			//printf("p headers  %d\n", ph.off);
			if(ph.type == ELF_PROG_LOAD){
				//load into memory
				code_va = mmap(&ph.vaddr, ph.memsz, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_ANONYMOUS | MAP_PRIVATE, 0, 0);
				//printf("memory address code_va %p\n", code_va);
				fseek (file, ph.off, SEEK_SET);
				
				//printf("ph offset %d\n", elf.phoff);
				fread(code_va, 1, ph.memsz, file);
				//fseek (file, elf.phoff, SEEK_SET);
				//printf("memsz ph %u, filesz %u\n", ph.memsz,ph.filesz);
				//lseek(file, elf.phentsize, SEEK_CUR);
				//break;*/
			}
			fseek(file, elf.phentsize, SEEK_CUR);
		}
		//entry = code_va + elf.entry;
		entry = code_va;
		fclose(file);

	}
	//printf(" we are here -- entry point %p\n", entry);
	/* Add your ELF loading code here */
	if (entry != NULL) {
		//printf("in if statement\n");
		sum = entry; 
		//printf("after sum = entry\n");
		ret = sum(1, 2);
		printf("sum:%d\n", ret); 
	};


}


