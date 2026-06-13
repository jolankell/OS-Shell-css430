#include <stdio.h>                 // printf, scanf                                                       
#include <string.h>                // bzero, strcmp                                                       
#include <stdlib.h>                // exit                                                                
#include <unistd.h>                // fork, execlp                                                        
#include <sys/types.h>             // wait                                                                
#include <sys/wait.h>              // wait
#include <iostream>                // cout, cint
#include <string>                  // c++ string, getline
#include <cstring>                 // strtok
#include <stack>                   // c++ stack

#define MAX_TOKENS 100             // the max # of tokens

using namespace std;

int main( ) {
  pid_t pid = 0;                    // a child process id to be returned from fork( )
  stack<pid_t> pid_stack;           // a pid stack of children in background
  string fullLine;                  // stores an fullLine from the keyboard.
  int status;                       // receives a termination status from a child
  char *token[MAX_TOKENS];          // tokenize fullLine
  bool background;                  // true if a command is given with &

  while( true ) {
    background = false;
    printf( "$ " );                 // print out a shell prompt
    getline( cin,  fullLine );      // read one line
    if ( fullLine.empty( ) || fullLine[0] == '&' || fullLine[0] == ';' || fullLine[0] == ' ') {      // go back to the top of while
      continue;
    }

    // set background true if the last character is '&'.
    // if the last character is '&' or ';', replace it with a space ' '.
    if(fullLine[fullLine.size() - 1] == '&') {
      background = true;
      fullLine[fullLine.size() - 1] = ' ';
    }
    else if(fullLine[fullLine.size() - 1] == ';') {
      fullLine[fullLine.size() - 1] = ' ';
    }
    
    const char* delimiter = " ";
    // tokenize fullLine with a space.
    token[0] = strtok( (char *)fullLine.c_str( ), delimiter); 
    for ( int i = 0; token[i] != NULL && i < 80; i++ ) {
      token[i + 1] = strtok(NULL, delimiter);
    }

    // token[0] is a command

    if(strcmp(token[0], "exit") == 0) {  // check if it's "exit"
      break;
    }
    else if (strcmp(token[0], "fg") == 0) { // if it's fg -> wait for pid on stack top, then pop
      if(pid_stack.empty() == false) {
        pid = pid_stack.top();
        waitpid(pid, NULL, 0);
        pid_stack.pop();
      }
      else {
        cout << "invalid command -- no processes running in background\n";
      }
    }
    else {  // token[0] == something to run
      // fork a child shell
      pid = fork();
      if(pid < 0) {
        cout <<("fork failed");
        continue;
      }                                 
      else if(pid == 0) {  // if we are the child
        // child should replace it with token[0] as possing the entire token
        if(execvp(token[0], token) == -1) { // if command is bad/child failed
          exit(-1);
        }
      }
      else {  // if we are the parent (shell)
        if(background == false) { // parent waits for the child if !background
          waitpid(pid, NULL, 0);
        }
        else { // background == true/put child pid onto stack
          pid_stack.push(pid);
        }
      }
    }
  }
  return 0;
}