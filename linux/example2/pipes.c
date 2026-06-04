#include <stdio.h>
#include <string.h>
#include <sys/types.h>

int main (int argc, char * argv[])
{
  int pipedes[2];
  pid_t pid;
  pipe(pipedes);
  pid = fork();
  printf("pid = %d\n", pid);
  if ( pid > 0 )  
  {  
    char  *str = "String passed via pipe\n";
    close(pipedes[0]);
    write(pipedes[1], (void *) str, strlen(str) + 1); 
    close(pipedes[1]);
    wait(NULL);
  }  
  else
  {
    char buf[1024];
    char buf_out[1024];
    int len;
    close(pipedes[1]);
    while ((len = read(pipedes[0], buf, 1024)) != 0)
    memset(buf_out, 0, len);  
    strcpy(buf_out, "pipe read: ");
    strcat(buf_out, buf);
    len = strlen(buf_out); 
    write(2, buf_out, len); 
    close(pipedes[0]);	
  }
  return 0;
}
