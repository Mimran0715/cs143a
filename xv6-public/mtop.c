#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[])
{
  /* Syscall invocation here */
  printf(1, "memory available: %d\n", memtop());
  int pid = fork();
  if(pid == 0){
	exit();
  }
  int i;
        char * name = malloc(250);
  for(i = 1; i < pid; i++){
        //char ** name_ptr = &name;
	//printf(1, "17 %d\n", i);
	printf(1, "pid: %d, name: %s, mem: %d\n", i,name,getmeminfo(i, name, 250));
  } 
  free(name);
  while(wait() !=  -1){
	
	//printf(1, "child still alive...");
  }

  exit();
}
