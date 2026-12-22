#include <stdio.h>
#include <string.h>
#include <signal.h>

// void sigint_handler(int signum) {
//   printf("Caught SIGINT (signal number %d)\n", signum);
// }

// int main(){
//   struct sigaction sa;
//   sa.sa_handler = sigint_handler;
//   sigemptyset(&sa.sa_mask);
//   sa.sa_flags = 0; /* Fara SA_RESTART ca fgets sa se deblocheze la SIGINT/SIGTERM */
//   sigaction(SIGINT, &sa, NULL);
  
//   while(1){
//     printf("Type something!\n");
//     char buffer[100];
//     if(fgets(buffer, sizeof(buffer), stdin) == NULL){
//       break;
//     }
//     printf("You typed: %s", buffer);
//   }
//   printf("Goodbye!\n");
// }

int main(){
  char buf[10] = "123456789";
  strncpy(buf, "Hello", sizeof(buf) - 1);
  printf("Buffer content: %s\n", buf);
  return 0;
}